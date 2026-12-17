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
// RESIZING (new)
//   The screen no longer has fixed pixel positions. layout() reads the current window size and
//   places everything: the cell size is the biggest that fits the free space, the board is
//   centred, the picker and the status line sit right under it. on_resize() simply calls layout().
//   client_width()/client_height() are only the DESIGN size (the size the window opens at).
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
#include <cstdlib>
#include <optional>
#include <string>
#include <type_traits>
#include <utility>
#include <vector>

constexpr int ID_CELL_BASE = 100;   // cell buttons get ids 100, 101, 102, ... = 100 + row * cols + col
constexpr int ID_PICK_BASE = 500;   // picker buttons get ids 500, 501, ... (never overlaps the cell ids)

// =============================================================================
// GameAdapter<T> : what a game must tell the GUI   (UNCHANGED)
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
// Layout (see Theme.h for the metrics):     BACK button (top left)
//                                           game name (painted by the main window)
//                                           the board  (white tiles on dark cells)
//                                           [picker buttons, only for SUS / Word / Numerical]
//                                           the status line ("Turn: ...", result)
// =============================================================================
template <typename T>
class BoardScreen : public GameScreen {
private:
    // ---- DESIGN-size constants (96 dpi, scale 1.0). Real pixels = theme::S(design value) ----
    static constexpr int  D_GAP = 5;          // space between picker buttons
    static constexpr int  D_STATUS_H = 44;    // status line height (two text lines fit)
    static constexpr int  D_PICK_H = 34;      // height of a picker button
    static constexpr int  D_PICK_W = 60;      // widest a picker button gets
    static constexpr int  D_LINE = 2;         // white grid line width
    static constexpr int  PICK_PER_ROW = 9;   // picker buttons per row (A-Z -> 3 rows)

    // Delay before a computer moves. Windows clamps tiny timers to ~10 ms, so this
    // is effectively "instant" but still lets each move be painted.
    // Set to e.g. 400 for a visible pause between computer moves.
    static constexpr UINT AI_DELAY_MS = 10;

    // ---- state ----
    std::shared_ptr<GameAdapter<T>>      adapter;   // the game-specific facts
    GameSetup                            setup;     // who plays each side
    std::unique_ptr<bgf::GameEngine<T>>  engine;    // the framework's turn manager
    HWND   parent = nullptr;                        // the main window
    HWND   back_btn = nullptr;                      // the BACK button
    HWND   status = nullptr;                        // the status line at the bottom
    std::vector<HWND> cells;                        // rows*cols handles; nullptr where there is a hole
    std::vector<HWND> pick_btns;                    // picker buttons (empty when the game has no picker)
    std::vector<T>    pick_vals;                    // the value behind each picker button
    bool   announced = false;                       // so the "Game Over" pop-up shows only once

    // White diamond outline behind the board (only for diamond-shaped boards, see is_diamond()).
    // layout() fills these in; paint_overlay() draws from them.
    bool   outline_on = false;
    int    outline_cx = 0, outline_cy = 0, outline_half = 0;

    // A diamond board: square, odd size, and a cell exists exactly when |r-mid| + |c-mid| <= mid.
    bool is_diamond() const {
        const int R = adapter->rows(), C = adapter->cols();
        if (R != C || R < 3 || R % 2 == 0) return false;
        const int mid = R / 2;
        for (int r = 0; r < R; ++r)
            for (int c = 0; c < C; ++c)
                if (adapter->cell_exists(r, c) != (std::abs(r - mid) + std::abs(c - mid) <= mid))
                    return false;
        return true;
    }

    // ---- design size (used for the opening window size and as the scale reference) ----
    // Bigger cells on smaller boards: 3x3 -> 120, up to 5x5 -> 80, larger -> 66.
    int design_cell() const {
        int n = std::max(adapter->rows(), adapter->cols());
        return (n <= 3) ? 120 : (n <= 5) ? 80 : 66;
    }
    int design_board_w() const { return adapter->cols() * (design_cell() - D_LINE) + D_LINE; }
    int design_board_h() const { return adapter->rows() * (design_cell() - D_LINE) + D_LINE; }
    int design_picker_h() const {
        int n = (int)adapter->picker_values().size();
        if (n == 0) return 0;
        int prow = (n + PICK_PER_ROW - 1) / PICK_PER_ROW;
        return prow * (D_PICK_H + D_GAP) - D_GAP;
    }

    static void place(HWND h, int x, int y, int w, int hh) {
        if (h) SetWindowPos(h, nullptr, x, y, w, hh, SWP_NOZORDER | SWP_NOACTIVATE);
    }

    // Place every control for the CURRENT window size (theme::scale() is already up to date).
    void layout() {
        if (!engine || !parent) return;
        RECT rc;
        GetClientRect(parent, &rc);
        const int W = rc.right, H = rc.bottom;
        const int R = adapter->rows(), C = adapter->cols();
        const int line = theme::line();
        const int gap = theme::S(D_GAP), pickH = theme::S(D_PICK_H), statusH = theme::S(D_STATUS_H);

        const int n = (int)pick_vals.size();
        const int prow = n ? (n + PICK_PER_ROW - 1) / PICK_PER_ROW : 0;
        const int pickBlock = prow ? prow * (pickH + gap) - gap : 0;

        const int sideM = theme::content_l();
        const int top = theme::game_board_top();
        const int bottomM = theme::S(14) + theme::panel_l();
        const int below = theme::S(14) + (pickBlock ? pickBlock + theme::S(10) : 0) + statusH;  // under the board

        // 1. the biggest square cell that fits the free space
        // A diamond's outline sticks out half a cell on every side, so count one extra cell.
        const bool diamond = is_diamond();
        const int ext = diamond ? 1 : 0;
        const int availW = std::max(1, W - 2 * sideM);
        const int availH = std::max(1, H - top - bottomM - below);
        const int cw = (availW - line) / (C + ext) + line;
        const int ch = (availH - line) / (R + ext) + line;
        const int size = std::max(theme::S(20), std::min(cw, ch));
        const int stp = size - line;                         // distance between two cells (they overlap by `line`)
        const int bw = C * stp + line, bh = R * stp + line;
        const int pad = diamond ? stp / 2 + line : 0;        // room for the outline around the board

        // 2. board + picker + status are one block, centred in the free area
        const int bx = (W - bw) / 2;
        const int groupH = bh + 2 * pad + below;
        const int by = top + std::max(0, (H - top - bottomM - groupH) / 2) + pad;

        outline_on = diamond;
        if (diamond) {
            outline_cx = bx + bw / 2;
            outline_cy = by + bh / 2;
            outline_half = (R / 2 + 1) * stp;                // every outer cell corner lies on this diamond
        }

        place(back_btn, sideM, theme::back_y(), theme::back_w(), theme::back_h());

        for (int r = 0; r < R; ++r)
            for (int c = 0; c < C; ++c)
                place(cells[r * C + c], bx + c * stp, by + r * stp, size, size);

        // 3. picker rows, each row centred under the board
        const int pickY = by + bh + pad + theme::S(14);
        if (n > 0) {
            const int per_row = std::min(n, PICK_PER_ROW);
            const int pw = std::max(theme::S(16), std::min(theme::S(D_PICK_W), (bw - (per_row - 1) * gap) / per_row));
            for (int i = 0; i < n; ++i) {
                const int row = i / PICK_PER_ROW, col = i % PICK_PER_ROW;
                const int in_row = std::min(PICK_PER_ROW, n - row * PICK_PER_ROW);
                const int row_w = in_row * pw + (in_row - 1) * gap;
                place(pick_btns[i], bx + (bw - row_w) / 2 + col * (pw + gap), pickY + row * (pickH + gap), pw, pickH);
            }
        }

        // 4. status line
        place(status, sideM, pickY + (pickBlock ? pickBlock + theme::S(10) : 0), availW, statusH);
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

    // DESIGN size of this screen (the window opens at this size x the DPI scale).
    int client_width()  const override {
        return std::max(theme::UI_W, design_board_w() + 2 * theme::D_CONTENT_L);
    }
    int client_height() const override {
        const int pb = design_picker_h();
        return theme::D_GAME_BOARD_TOP + design_board_h() + 14 + (pb ? pb + 10 : 0)
            + D_STATUS_H + 14 + theme::D_PANEL_L;
    }

    // Build everything: engine, grid, picker, BACK button, status line. layout() places them.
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

        // 2. BACK button. The main window handles ID_BACK.
        back_btn = theme::button(parent, "BACK", 0, 0, 10, 10, ID_BACK);

        // 3. The button grid. Cell (r, c) gets id = ID_CELL_BASE + r * cols + c.
        cells.assign(adapter->rows() * adapter->cols(), nullptr);
        for (int r = 0; r < adapter->rows(); ++r)
            for (int c = 0; c < adapter->cols(); ++c) {
                if (!adapter->cell_exists(r, c)) continue;          // leave holes empty
                int id = ID_CELL_BASE + r * adapter->cols() + c;
                cells[r * adapter->cols() + c] = theme::button(parent, " ", 0, 0, 10, 10,
                    id, theme::Kind::Cell);
            }

        // 4. The value picker (only for games that override picker_values())
        pick_vals = adapter->picker_values();
        for (int i = 0; i < (int)pick_vals.size(); ++i) {
            std::string t = adapter->picker_text(pick_vals[i]);
            pick_btns.push_back(theme::button(parent, t.c_str(), 0, 0, 10, 10,
                ID_PICK_BASE + i, theme::Kind::Pick));
        }

        // 5. Status line under the board / picker
        status = theme::status_label(parent, 0, 0, 10, 10);

        layout();              // put everything where it belongs for the current window size
        refresh();             // show the empty board + "Turn: ..."
        schedule_computer();   // if a computer plays first, start its turn
    }

    // The window was resized: re-place every control.
    void on_resize() override { layout(); }

    // Background decoration, drawn behind the buttons: the white diamond outline.
    void paint_overlay(HDC dc) override {
        if (outline_on)
            theme::diamond_outline(dc, outline_cx, outline_cy, outline_half,
                std::max(3, theme::S(4)), theme::WHITE);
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