// =============================================================================
// Adapter_FourByFour.h  -  GUI adapter for #7 4 x 4 Tic-Tac-Toe (tokens MOVE)   (owner: Student 4)
// One move = TWO clicks (pick a token, then pick the destination).
// Checked against FourxFourTTT.cpp:
//   board class  FourxFourTTTBoard   (NOT FourByFourBoard)      header FourxFourTTT.h
//   AI class     FourxFourTTTMinimaxPlayer(name, symbol)
//   symbols      'X' (first) and 'O'
//   update_board REQUIRES a move with an origin (the 5-argument Move) to a horizontally/vertically
//                adjacent EMPTY cell, and the origin must hold the mover's token.
// =============================================================================
#pragma once
#include "AdapterHelpers.h"
#include <cstdlib>
#include <optional>
#include <utility>

#define FOURBYFOUR_READY 1     // TODO 0: set to 1 when the CHECKLIST at the bottom passes

#if FOURBYFOUR_READY
#include "FourxFourTTT.h"

class FourByFourAdapter : public GameAdapter<char> {
private:
    std::optional<std::pair<int, int>> selected;     // the token chosen by the first click

public:
    int rows() const override { return 4; }
    int cols() const override { return 4; }

    std::shared_ptr<bgf::Board<char>> make_board() const override {
        return std::make_shared<FourxFourTTTBoard>();   // DONE: real class name
    }

    std::shared_ptr<bgf::Player<char>> make_player(int index, PlayerKind kind) const override {
        char sym = (index == 0) ? 'X' : 'O';
        std::string name = std::string("Player ") + sym;
        return build_player<char>(name, sym, kind,
            [=] { return std::make_shared<FourxFourTTTMinimaxPlayer>(name, sym); });
    }

    // DONE: the two-click logic.
    //   click on an own token            -> select it (click it again = deselect), no move yet
    //   click on an adjacent EMPTY cell  -> move the selected token there
    //   anything else                    -> ignored, the selection is kept
    std::optional<bgf::Move<char>> click_to_move(int r, int c,
        const bgf::Player<char>& who, const bgf::Board<char>& board) override
    {
        const char me = who.get_symbol();
        const char opp = (me == 'X') ? 'O' : 'X';
        const char clicked = board.get_cell(r, c);

        if (clicked == me) {                                         // click 1 (or change of selection)
            if (selected && selected->first == r && selected->second == c) selected.reset();
            else selected = std::make_pair(r, c);
            return std::nullopt;                                     // not a complete move yet
        }
        if (!selected) return std::nullopt;                          // nothing selected yet
        if (clicked == opp) return std::nullopt;                     // occupied by the opponent
        if (std::abs(r - selected->first) + std::abs(c - selected->second) != 1)
            return std::nullopt;                                     // not adjacent (no diagonal / jump)

        auto from = *selected;                                       // click 2: build the move
        selected.reset();
        return bgf::Move<char>(r, c, me, from.first, from.second);   // 5-argument constructor stores the origin
    }

    // DONE (polish): the selected token is shown as "[X]" so the player sees the first click.
    std::string cell_text_at(int r, int c, const char& value) const override {
        std::string t = cell_text(value);
        if (selected && selected->first == r && selected->second == c && !t.empty()) return "[" + t + "]";
        return t;
    }
};

#define GUI_FOURBYFOUR screen_of<char, FourByFourAdapter>()
#else
#define GUI_FOURBYFOUR nullptr
#endif

// CHECKLIST
//  [ ] TODO 1: open FourxFourTTT.h: BLANK must be ' '.
//  [ ] TODO 2: the start position must match the assignment picture (O X O X on top, X O X O at the bottom).
//  [ ] TODO 3: click a token ("[X]" appears), click an adjacent empty cell: it moves. Diagonal / far clicks do nothing.
//  [ ] TODO 4: align 3 in a row / column / diagonal: the pop-up names the right player.
//  [ ] TODO 5: Human vs Random and Human vs Smart AI (the AI move also has an origin; both work through get_valid_moves).