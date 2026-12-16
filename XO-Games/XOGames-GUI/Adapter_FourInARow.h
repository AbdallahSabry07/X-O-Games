// =============================================================================
// Adapter_FourInARow.h  -  GUI adapter for #2 Four-in-a-row (6 x 7)   (owner: Student 1)
// Checked against FourInARow.cpp:
//   board class  FourInARowBoard      header FourInARow.h
//   AI class     FourInARowMinimaxPlayer(name, symbol)
//   symbols      'X' (first) and 'O'
//   gravity      FourInARowBoard::update_board() IGNORES the row of the move and drops the mark
//                to the lowest empty cell of column y itself (a full column returns false).
//                So the DEFAULT click_to_move (Move(r, c, symbol)) is already correct: clicking
//                ANY cell of a column drops the mark. No click_to_move override is needed.
// =============================================================================
#pragma once
#include "AdapterHelpers.h"

#define FOURINAROW_READY 1     // TODO 0: set to 1 when the CHECKLIST at the bottom passes

#if FOURINAROW_READY
#include "FourInARow.h"

class FourInARowAdapter : public GameAdapter<char> {
public:
    int rows() const override { return 6; }
    int cols() const override { return 7; }

    std::shared_ptr<bgf::Board<char>> make_board() const override {
        return std::make_shared<FourInARowBoard>();
    }

    std::shared_ptr<bgf::Player<char>> make_player(int index, PlayerKind kind) const override {
        char sym = (index == 0) ? 'X' : 'O';
        std::string name = std::string("Player ") + sym;
        return build_player<char>(name, sym, kind,
            [=] { return std::make_shared<FourInARowMinimaxPlayer>(name, sym); });
    }
};

#define GUI_FOURINAROW screen_of<char, FourInARowAdapter>()
#else
#define GUI_FOURINAROW nullptr
#endif

// CHECKLIST
//  [ ] TODO 1: open FourInARow.h: BLANK must be ' '.
//  [ ] TODO 2: click the TOP cell of a column: the mark must land at the BOTTOM; click a full column: nothing happens.
//  [ ] TODO 3: win horizontally, vertically and diagonally; then fill the board for "Draw!".
//  [ ] TODO 4: Human vs Smart AI (the AI looks several moves ahead; the window may pause for a moment).