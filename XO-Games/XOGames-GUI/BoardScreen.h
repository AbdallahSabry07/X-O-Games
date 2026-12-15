// =============================================================================
// BoardScreen.h
// -----------------------------------------------------------------------------
// Contains two things:
//
//  1. GameAdapter<T>  - a tiny interface each game fills in with ITS OWN facts
//                       (board size, holes, how to build the board and players,
//                        how a click becomes a move). Game classes are never edited.
//
//  2. BoardScreen<T>  - ONE generic screen that works for every game:
//                       builds the engine + button grid, handles human clicks,
//                       runs computer turns on a timer, refreshes the display.
//
// FLOW OF ONE TURN
//   human clicks a cell -> on_command() -> adapter->click_to_move() -> engine->submit_move()
//   -> refresh() -> if the next player is a computer, start a timer
//   timer ticks        -> on_timer()   -> engine->step_ai() -> refresh() -> maybe another timer
// =============================================================================
#pragma once
#include "GameScreen.h"
#include "BoardGame_Framework.h"
#include <algorithm>
#include <array>
#include <optional>
#include <string>
#include <type_traits>
#include <utility>
#include <vector>

constexpr int ID_CELL_BASE = 100;   // cell buttons get ids 100, 101, 102, ... = 100 + row * cols + col

// =============================================================================
// GameAdapter<T> : what a game must tell the GUI
// =============================================================================
template <typename T>
class GameAdapter {
public:
    virtual ~GameAdapter() = default;

    // ---- board shape ----
    virtual int  rows() const = 0;
    virtual int  cols() const = 0;
    // Return false for cells that do not exist (Diamond, Pyramid). No button is created there.
    virtual bool cell_exists(int r, int c) const { return true; }

    // ---- framework objects ----
    virtual std::shared_ptr<bgf::Board<T>> make_board() const = 0;

    // index 0 = first player, 1 = second player. kind comes from the menu (Human/Random/Smart).
    virtual std::shared_ptr<bgf::Player<T>> make_player(int index, PlayerKind kind) const = 0;

    // ---- display ----
    // Text shown on a cell button. Default: a blank cell shows nothing.
    // (if constexpr picks the char version or the int version when the template is compiled)
    virtual std::string cell_text(const T& value) const {
        if constexpr (std::is_same_v<T, char>)
            return (value == ' ') ? "" : std::string(1, value);
        else
            return (value == 0) ? "" : std::to_string(value);
    }

    // ---- input ----
    // Turns a click on cell (r, c) into a move for player `who`.
    // Return std::nullopt when the click does not make a complete move yet
    // (e.g. the first click of a two-click game, or a click on a full column).
    // DEFAULT (works for XO, 5x5, Misere, Diamond, Pyramid, Infinity, Memory):
    //   place the current player's own symbol on the clicked cell.
    // `board` is given so a game can look at the grid (Four-in-a-row needs this).
    virtual std::optional<bgf::Move<T>> click_to_move(int r, int c,
        const bgf::Player<T>& who, const bgf::Board<T>& board) {
        return bgf::Move<T>(r, c, who.get_symbol());
    }
};

// =============================================================================
// BoardScreen<T> : the generic game screen
// =============================================================================
template <typename T>
class BoardScreen : public GameScreen {
private:
    // ---- layout constants (pixels) ----
    static constexpr int  MARGIN = 20;       // space around the board
    static constexpr int  GAP = 5;           // space between cells
    static constexpr int  TOP = 55;          // y where the board starts (status label is above)
    static constexpr int  STATUS_H = 25;     // status label height
    static constexpr int  BTN_H = 35;        // "Back" button height

    // Delay before a computer moves. Windows clamps tiny timers to ~10 ms, so this
    // is effectively "instant" but still lets each move be painted.
    // Set to e.g. 400 for a visible pause between computer moves.
    static constexpr UINT AI_DELAY_MS = 10;

    // ---- state ----
    std::shared_ptr<GameAdapter<T>>      adapter;   // the game-specific facts
    GameSetup                            setup;     // who plays each side
    std::unique_ptr<bgf::GameEngine<T>>  engine;    // the framework's turn manager
    HWND   parent = nullptr;                        // the main window
    HWND   status = nullptr;                        // the "Turn: ..." label
    std::vector<HWND> cells;                        // rows*cols handles; nullptr where there is a hole
    HFONT  font = nullptr;                          // big font for the cell buttons
    bool   announced = false;                       // so the "Game Over" pop-up shows only once

    // Bigger cells on smaller boards: 3x3 -> 100px, up to 5x5 -> 70px, larger -> 60px.
    int cell_size() const {
        int n = std::max(adapter->rows(), adapter->cols());
        return (n <= 3) ? 100 : (n <= 5) ? 70 : 60;
    }
    // Total board size: cells * (size + gap) - gap  (no gap after the last cell)
    int board_w() const { return adapter->cols() * (cell_size() + GAP) - GAP; }
    int board_h() const { return adapter->rows() * (cell_size() + GAP) - GAP; }

    // Copy the board into the buttons and update the status line.
    void refresh() {
        // get_display_matrix() (not get_board_matrix()) so Memory Tic-Tac-Toe can hide its marks.
        const auto matrix = engine->get_board().get_display_matrix();
        for (int r = 0; r < adapter->rows(); ++r)
            for (int c = 0; c < adapter->cols(); ++c) {
                HWND h = cells[r * adapter->cols() + c];
                if (!h) continue;                                   // a hole has no button
                SetWindowTextA(h, adapter->cell_text(matrix[r][c]).c_str());
            }

        if (engine->get_status() == bgf::GameStatus::IN_PROGRESS) {
            std::string turn = "Turn: " + engine->get_current_player().get_name();
            SetWindowTextA(status, turn.c_str());
        }
        else {
            std::string msg = engine->get_status_message();         // e.g. "Alice wins!" or "Draw!"
            SetWindowTextA(status, msg.c_str());
            if (!announced) {                                       // show the pop-up only once
                announced = true;
                MessageBoxA(parent, msg.c_str(), "Game Over", MB_OK);
            }
        }
    }

    // If the player who moves next is a computer, ask Windows to call on_timer() soon.
    void schedule_computer() {
        if (engine->get_status() == bgf::GameStatus::IN_PROGRESS &&
            engine->get_current_player().get_type() != bgf::PlayerType::HUMAN)
            SetTimer(parent, TIMER_AI, AI_DELAY_MS, nullptr);
    }

public:
    BoardScreen(std::shared_ptr<GameAdapter<T>> a, const GameSetup& s)
        : adapter(std::move(a)), setup(s) {}

    ~BoardScreen() override {
        if (parent) KillTimer(parent, TIMER_AI);    // never leave a timer running for a dead screen
        if (font)   DeleteObject(font);             // free the GDI font
    }

    // Window size this screen needs (the main window resizes itself to this).
    int client_width()  const override { return board_w() + 2 * MARGIN; }
    int client_height() const override { return TOP + board_h() + 15 + BTN_H + MARGIN; }

    // Build everything: engine, label, button grid, Back button.
    void create(HWND p) override {
        parent = p;

        // 1. The framework objects: board, two players, engine (nullptr = no console UI,
        //    because Windows draws the screen).
        auto board = adapter->make_board();
        std::array<std::shared_ptr<bgf::Player<T>>, 2> players = {
            adapter->make_player(0, setup.p1),
            adapter->make_player(1, setup.p2)
        };
        engine = std::make_unique<bgf::GameEngine<T>>(board, players, nullptr);

        // 2. Status label above the board
        status = CreateWindowA("STATIC", "", WS_VISIBLE | WS_CHILD | SS_CENTER,
            MARGIN, 15, board_w(), STATUS_H, parent, nullptr, nullptr, nullptr);
        SendMessageA(status, WM_SETFONT, (WPARAM)GetStockObject(DEFAULT_GUI_FONT), TRUE);

        // 3. Bold font whose height follows the cell size
        font = CreateFontA(cell_size() * 55 / 100, 0, 0, 0, FW_BOLD, FALSE, FALSE, FALSE,
            DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
            DEFAULT_QUALITY, DEFAULT_PITCH | FF_SWISS, "Segoe UI");

        // 4. The button grid. Cell (r, c) gets id = ID_CELL_BASE + r * cols + c.
        int size = cell_size();
        cells.assign(adapter->rows() * adapter->cols(), nullptr);
        for (int r = 0; r < adapter->rows(); ++r)
            for (int c = 0; c < adapter->cols(); ++c) {
                if (!adapter->cell_exists(r, c)) continue;          // leave holes empty
                int id = ID_CELL_BASE + r * adapter->cols() + c;
                HWND h = CreateWindowA("BUTTON", " ", WS_VISIBLE | WS_CHILD,
                    MARGIN + c * (size + GAP), TOP + r * (size + GAP), size, size,
                    parent, (HMENU)(INT_PTR)id, nullptr, nullptr);
                SendMessageA(h, WM_SETFONT, (WPARAM)font, TRUE);
                cells[r * adapter->cols() + c] = h;
            }

        // 5. Back button under the board (the main window handles ID_BACK)
        HWND back = CreateWindowA("BUTTON", "Back to menu", WS_VISIBLE | WS_CHILD,
            MARGIN, TOP + board_h() + 15, board_w(), BTN_H,
            parent, (HMENU)ID_BACK, nullptr, nullptr);
        SendMessageA(back, WM_SETFONT, (WPARAM)GetStockObject(DEFAULT_GUI_FONT), TRUE);

        refresh();             // show the empty board + "Turn: ..."
        schedule_computer();   // if a computer plays first, start its turn
    }

    // A button was clicked.
    void on_command(int id) override {
        // Ignore anything that is not one of our cell buttons
        if (id < ID_CELL_BASE || id >= ID_CELL_BASE + adapter->rows() * adapter->cols()) return;

        // Ignore clicks after the game ended
        if (engine->get_status() != bgf::GameStatus::IN_PROGRESS) return;

        // Ignore clicks while it is a computer's turn
        const bgf::Player<T>& who = engine->get_current_player();
        if (who.get_type() != bgf::PlayerType::HUMAN) return;

        // Button id -> (row, col): reverse of id = base + row * cols + col
        int index = id - ID_CELL_BASE;
        int r = index / adapter->cols();
        int c = index % adapter->cols();

        // Let the game turn the click into a move (nullopt = not a full move yet)
        auto move = adapter->click_to_move(r, c, who, engine->get_board());
        if (!move) return;

        // The engine validates the move (occupied cell, wrong rule...). Invalid -> ignore silently.
        if (!engine->submit_move(*move)) return;

        refresh();
        schedule_computer();   // if the next player is a computer, let it move
    }

    // The timer ticked: it is a computer's turn.
    void on_timer() override {
        KillTimer(parent, TIMER_AI);       // handle exactly one tick at a time
        if (!engine) return;

        if (engine->step_ai()) {           // the computer chooses and plays a move
            refresh();
            schedule_computer();           // maybe the NEXT player is a computer too
        }
        // if step_ai() failed we stop, so a broken AI can't spin forever
    }
};
