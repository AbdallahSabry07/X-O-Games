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
//                       (colours / fonts / drawing of the buttons live in Theme.h)
//
// FLOW OF ONE TURN
//   human clicks a cell -> on_command() -> adapter->click_to_move() -> engine->submit_move()
//   -> refresh() -> if the next player is a computer, start a timer
//   timer ticks        -> on_timer()   -> engine->step_ai() -> refresh() -> maybe another timer
//
// OPTIONAL "VALUE PICKER" (SUS: S/U, Word: A-Z, Numerical: 1-9)
//   In these games the move carries a value the HUMAN chooses (a letter / a number),
//   which is NOT the player's own symbol. An adapter turns the picker on by overriding
//   picker_values(). BoardScreen then draws a row of buttons under the board:
//       click a picker button (it shows [S]) -> click a cell -> the default click_to_move
//       builds Move(r, c, picked value). The pick is cleared after every move.
//   An adapter that does NOT override picker_values() has no picker and nothing changes.
// =============================================================================
#pragma once
#include "GameScreen.h"
#include "Theme.h"
#include "BoardGame_Framework.h"
#include <algorithm>
#include <array>
#include <optional>
#include <string>
#include <type_traits>
#include <utility>
#include <vector>

constexpr int ID_CELL_BASE = 100;   // cell buttons get ids 100, 101, 102, ... = 100 + row * cols + col
constexpr int ID_PICK_BASE = 500;   // picker buttons get ids 500, 501, ... (never overlaps the cell ids)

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
    // NOTE: the player's symbol is its IDENTITY for the board (is_win(player) reads it), so it
    // must be exactly what that game's console UI used in setup_players().
    virtual std::shared_ptr<bgf::Player<T>> make_player(int index, PlayerKind kind) const = 0;

    // ---- display ----
    // Text shown on a cell button. Default: a blank cell (' ' or 0) shows nothing.
    // (if constexpr picks the char version or the int version when the template is compiled)
    virtual std::string cell_text(const T& value) const {
        if constexpr (std::is_same_v<T, char>)
            return (value == ' ') ? "" : std::string(1, value);
        else
            return (value == 0) ? "" : std::to_string(value);
    }

    // Same as cell_text but also knows WHICH cell (r, c). BoardScreen calls this one.
    // Override it only when a cell must look different depending on its position
    // (4x4 uses it to show the selected token as "[X]").
    virtual std::string cell_text_at(int r, int c, const T& value) const {
        return cell_text(value);
    }

    // Memory Tic-Tac-Toe hides its marks while playing. Return true to show the REAL
    // board (get_board_matrix) once the game is over, so the players can see the result.
    virtual bool reveal_when_over() const { return false; }

    // ---- optional value picker (see the top of this file) ----
    // The values the human can choose from. EMPTY (default) = this game has no picker.
    virtual std::vector<T> picker_values() const { return {}; }
    // Word used in the status line: "pick a letter" / "pick a number".
    virtual std::string picker_name() const { return "value"; }
    // Text on a picker button. Default: the value itself ('S', 'A', 7 ...).
    virtual std::string picker_text(const T& value) const {
        if constexpr (std::is_same_v<T, char>) return std::string(1, value);
        else                                   return std::to_string(value);
    }
    // Is this value selectable right now for player `who`? (Numerical: right parity AND not used.)
    virtual bool picker_enabled(const T& value, const bgf::Player<T>& who,
        const bgf::Board<T>& board) const {
        return true;
    }

    bool has_picker() const { return !picker_values().empty(); }
    void set_pick(const T& v) { pick = v; }
    void clear_pick() { pick.reset(); }
    const std::optional<T>& current_pick() const { return pick; }

    // ---- input ----
    // Turns a click on cell (r, c) into a move for player `who`.
    // Return std::nullopt when the click does not make a complete move yet
    // (e.g. the first click of a two-click game, or no value picked yet).
    // DEFAULT (works for XO, 5x5, Misere, Diamond, Pyramid, Infinity, Memory,
    //          AND for Four-in-a-row because FourInARowBoard::update_board drops the mark itself):
    //   - no picker : place the current player's own symbol on the clicked cell
    //   - with picker: place the PICKED value (nothing happens until one is picked)
    // `board` is given so a game can look at the grid (4x4 needs this).
    virtual std::optional<bgf::Move<T>> click_to_move(int r, int c,
        const bgf::Player<T>& who, const bgf::Board<T>& board) {
        if (has_picker()) {
            if (!pick) return std::nullopt;
            return bgf::Move<T>(r, c, *pick);
        }
        return bgf::Move<T>(r, c, who.get_symbol());
    }

protected:
    std::optional<T> pick;      // the value chosen on the picker (only used when a picker exists)
};

// =============================================================================
// BoardScreen<T> : the generic game screen
// Layout (see Theme.h for the constants):   BACK button (top left)
//                                           game name (painted by the main window)
//                                           the board  (white tiles on dark cells)
//                                           [picker buttons, only for SUS / Word / Numerical]
//                                           the status line ("Turn: ...", result)
// =============================================================================
template <typename T>
class BoardScreen : public GameScreen {
private:
    // ---- layout constants (pixels) ----
    static constexpr int  CELL_LINE = 2;     // width of the white grid lines (neighbouring cells overlap by this)
    static constexpr int  GAP = 5;           // space between picker buttons
    static constexpr int  STATUS_H = 44;     // status line height (two text lines fit)
    static constexpr int  PICK_H = 34;       // height of a picker button
    static constexpr int  PICK_PER_ROW = 9;  // picker buttons per row (A-Z -> 3 rows)

    // Delay before a computer moves. Windows clamps tiny timers to ~10 ms, so this
    // is effectively "instant" but still lets each move be painted.
    // Set to e.g. 400 for a visible pause between computer moves.
    static constexpr UINT AI_DELAY_MS = 10;

    // ---- state ----
    std::shared_ptr<GameAdapter<T>>      adapter;   // the game-specific facts
    GameSetup                            setup;     // who plays each side
    std::unique_ptr<bgf::GameEngine<T>>  engine;    // the framework's turn manager
    HWND   parent = nullptr;                        // the main window
    HWND   status = nullptr;                        // the status line at the bottom
    std::vector<HWND> cells;                        // rows*cols handles; nullptr where there is a hole
    std::vector<HWND> pick_btns;                    // picker buttons (empty when the game has no picker)
    std::vector<T>    pick_vals;                    // the value behind each picker button
    bool   announced = false;                       // so the "Game Over" pop-up shows only once

    // Bigger cells on smaller boards: 3x3 -> 120px, up to 5x5 -> 80px, larger -> 66px.
    int cell_size() const {
        int n = std::max(adapter->rows(), adapter->cols());
        return (n <= 3) ? 120 : (n <= 5) ? 80 : 66;
    }
    int step() const { return cell_size() - CELL_LINE; }          // distance between two cells
    int board_w() const { return adapter->cols() * step() + CELL_LINE; }
    int board_h() const { return adapter->rows() * step() + CELL_LINE; }
    int board_x() const { return (client_width() - board_w()) / 2; }   // the board is centred

    // Picker (S/U, A-Z, 1-9) sits under the board; block = its height (0 when there is none).
    int picker_y() const { return theme::GAME_BOARD_TOP + board_h() + 14; }
    int picker_block_h() const {
        int n = (int)adapter->picker_values().size();
        if (n == 0) return 0;
        int prow = (n + PICK_PER_ROW - 1) / PICK_PER_ROW;
        return prow * (PICK_H + GAP) - GAP;
    }
    int status_y() const {
        int pb = picker_block_h();
        return picker_y() + (pb ? pb + 10 : 0);
    }

    void set_status(const std::string& s) {
        SetWindowTextA(status, s.c_str());
        InvalidateRect(status, nullptr, FALSE);     // owner-drawn label: ask for a repaint
    }

    // Enable/disable the picker buttons and mark the chosen one with [ ].
    void refresh_picker() {
        if (pick_btns.empty()) return;
        const auto& who = engine->get_current_player();
        const bool human_turn = engine->get_status() == bgf::GameStatus::IN_PROGRESS &&
            who.get_type() == bgf::PlayerType::HUMAN;

        std::vector<bool> ok(pick_vals.size(), false);
        for (size_t i = 0; i < pick_vals.size(); ++i) {
            ok[i] = human_turn && adapter->picker_enabled(pick_vals[i], who, engine->get_board());
            const auto& cur = adapter->current_pick();
            if (cur && *cur == pick_vals[i] && !ok[i]) adapter->clear_pick();   // chosen value no longer allowed
        }
        for (size_t i = 0; i < pick_vals.size(); ++i) {
            const auto& cur = adapter->current_pick();
            std::string t = adapter->picker_text(pick_vals[i]);
            if (cur && *cur == pick_vals[i]) t = "[" + t + "]";       // "[S]" is drawn highlighted
            SetWindowTextA(pick_btns[i], t.c_str());
            EnableWindow(pick_btns[i], ok[i] ? TRUE : FALSE);
        }
    }

    // Copy the board into the buttons and update the status line.
    void refresh() {
        const bool over = engine->get_status() != bgf::GameStatus::IN_PROGRESS;

        // get_display_matrix() (not get_board_matrix()) so Memory Tic-Tac-Toe can hide its marks,
        // except after the game when the adapter asks to reveal them.
        const auto matrix = (over && adapter->reveal_when_over())
            ? engine->get_board().get_board_matrix()
            : engine->get_board().get_display_matrix();
        for (int r = 0; r < adapter->rows(); ++r)
            for (int c = 0; c < adapter->cols(); ++c) {
                HWND h = cells[r * adapter->cols() + c];
                if (!h) continue;                                   // a hole has no button
                SetWindowTextA(h, adapter->cell_text_at(r, c, matrix[r][c]).c_str());
            }

        refresh_picker();

        if (!over) {
            const auto& who = engine->get_current_player();
            std::string turn = "Turn: " + who.get_name();
            if (adapter->has_picker() && who.get_type() == bgf::PlayerType::HUMAN) {
                const auto& cur = adapter->current_pick();
                if (cur) turn += " - " + adapter->picker_name() + " " + adapter->picker_text(*cur) + ", now click a cell";
                else     turn += " - pick a " + adapter->picker_name();
            }
            set_status(turn);
        }
        else {
            std::string msg = engine->get_status_message();         // e.g. "Alice wins!" or "Draw!"
            set_status(msg);
            if (!announced) {                                       // show the pop-up only once
                announced = true;
                UpdateWindow(parent);                               // paint the final board before the pop-up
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
    }

    // Window size this screen needs (the main window resizes itself to this).
    int client_width()  const override { return std::max(theme::UI_W, board_w() + 2 * theme::CONTENT_L); }
    int client_height() const override { return status_y() + STATUS_H + 14 + theme::PANEL_L; }

    // Build everything: engine, grid, picker, BACK button, status line.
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

        // 2. BACK button (top left of the panel). The main window handles ID_BACK.
        theme::button(parent, "BACK", theme::CONTENT_L, theme::BACK_Y, theme::BACK_W, theme::BACK_H, ID_BACK);

        // 3. The button grid. Cell (r, c) gets id = ID_CELL_BASE + r * cols + c.
        const int size = cell_size();
        cells.assign(adapter->rows() * adapter->cols(), nullptr);
        for (int r = 0; r < adapter->rows(); ++r)
            for (int c = 0; c < adapter->cols(); ++c) {
                if (!adapter->cell_exists(r, c)) continue;          // leave holes empty
                int id = ID_CELL_BASE + r * adapter->cols() + c;
                cells[r * adapter->cols() + c] = theme::button(parent, " ",
                    board_x() + c * step(), theme::GAME_BOARD_TOP + r * step(), size, size,
                    id, theme::Kind::Cell);
            }

        // 4. The value picker (only for games that override picker_values()): centred rows
        //    of buttons under the board, PICK_PER_ROW per row.
        pick_vals = adapter->picker_values();
        const int n = (int)pick_vals.size();
        if (n > 0) {
            int per_row = std::min(n, PICK_PER_ROW);
            int pw = std::min(60, (board_w() - (per_row - 1) * GAP) / per_row);   // button width
            for (int i = 0; i < n; ++i) {
                int row = i / PICK_PER_ROW, col = i % PICK_PER_ROW;
                int in_row = std::min(PICK_PER_ROW, n - row * PICK_PER_ROW);       // buttons on this row
                int row_w = in_row * pw + (in_row - 1) * GAP;
                int x = board_x() + (board_w() - row_w) / 2 + col * (pw + GAP);    // centre the row
                int y = picker_y() + row * (PICK_H + GAP);
                std::string t = adapter->picker_text(pick_vals[i]);
                pick_btns.push_back(theme::button(parent, t.c_str(), x, y, pw, PICK_H,
                    ID_PICK_BASE + i, theme::Kind::Pick));
            }
        }

        // 5. Status line under the board / picker
        status = theme::status_label(parent, theme::CONTENT_L, status_y(),
            client_width() - 2 * theme::CONTENT_L, STATUS_H);

        refresh();             // show the empty board + "Turn: ..."
        schedule_computer();   // if a computer plays first, start its turn
    }

    // A button was clicked.
    void on_command(int id) override {
        if (!engine) return;

        // Ignore clicks after the game ended
        if (engine->get_status() != bgf::GameStatus::IN_PROGRESS) return;

        // Ignore clicks while it is a computer's turn
        const bgf::Player<T>& who = engine->get_current_player();
        if (who.get_type() != bgf::PlayerType::HUMAN) return;

        // A picker button: remember the chosen value (if it is allowed right now)
        int np = (int)pick_vals.size();
        if (id >= ID_PICK_BASE && id < ID_PICK_BASE + np) {
            const T& v = pick_vals[id - ID_PICK_BASE];
            if (adapter->picker_enabled(v, who, engine->get_board())) adapter->set_pick(v);
            refresh();
            return;
        }

        // Ignore anything that is not one of our cell buttons
        if (id < ID_CELL_BASE || id >= ID_CELL_BASE + adapter->rows() * adapter->cols()) return;

        // Button id -> (row, col): reverse of id = base + row * cols + col
        int index = id - ID_CELL_BASE;
        int r = index / adapter->cols();
        int c = index % adapter->cols();

        // Let the game turn the click into a move (nullopt = not a full move yet)
        auto move = adapter->click_to_move(r, c, who, engine->get_board());
        if (!move) {
            refresh();         // the adapter may have changed something to show (4x4 selection, "pick a letter")
            return;
        }

        // The engine validates the move (occupied cell, wrong rule...). Invalid -> tell the player.
        if (!engine->submit_move(*move)) {
            refresh();
            set_status("Invalid move - try again");
            return;
        }

        adapter->clear_pick();   // every move needs a fresh pick (no effect for games without a picker)
        refresh();
        schedule_computer();     // if the next player is a computer, let it move
    }

    // The timer ticked: it is a computer's turn.
    void on_timer() override {
        KillTimer(parent, TIMER_AI);       // handle exactly one tick at a time
        if (!engine) return;

        if (engine->step_ai()) {           // the computer chooses and plays a move
            refresh();
            schedule_computer();           // maybe the NEXT player is a computer too
        }
        else if (engine->get_status() == bgf::GameStatus::IN_PROGRESS) {
            // if step_ai() failed we stop, so a broken AI can't spin forever - but say so
            set_status("The computer could not find a move");
        }
    }
};