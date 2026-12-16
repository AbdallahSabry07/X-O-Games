// =============================================================================
// Adapter_Diamond.h  -  GUI adapter for #6 Diamond Tic-Tac-Toe (5x5 diamond)   (owner: Student 3)
// Checked against diamond.cpp:
//   board class  DiamondBoard           header diamond.h
//   AI class     DiamondMinimaxPlayer(name, symbol)
//   symbols      'X' and 'O'
//   shape        the constructor makes a cell playable when |i-2| + |j-2| <= 2 (13 cells) and marks
//                the other 12 as BLOCKED ('#'). cell_exists below uses the SAME rule, so the
//                buttons match the board exactly (the draw happens after 13 moves).
// =============================================================================
#pragma once
#include "AdapterHelpers.h"
#include <cstdlib>

#define DIAMOND_READY 1     // TODO 0: set to 1 when the CHECKLIST at the bottom passes

#if DIAMOND_READY
#include "diamond.h"

class DiamondAdapter : public GameAdapter<char> {
public:
    int rows() const override { return 5; }
    int cols() const override { return 5; }

    // Same formula as the DiamondBoard constructor: no button for the 12 corner cells.
    bool cell_exists(int r, int c) const override {
        return std::abs(r - 2) + std::abs(c - 2) <= 2;
    }

    std::shared_ptr<bgf::Board<char>> make_board() const override {
        return std::make_shared<DiamondBoard>();
    }

    std::shared_ptr<bgf::Player<char>> make_player(int index, PlayerKind kind) const override {
        char sym = (index == 0) ? 'X' : 'O';
        std::string name = std::string("Player ") + sym;
        return build_player<char>(name, sym, kind,
            [=] { return std::make_shared<DiamondMinimaxPlayer>(name, sym); });
    }
};

#define GUI_DIAMOND screen_of<char, DiamondAdapter>()
#else
#define GUI_DIAMOND nullptr
#endif

// CHECKLIST
//  [ ] TODO 1: open diamond.h: BLANK must be ' ' (BLOCKED cells never get a button, so '#' is never shown).
//  [ ] TODO 2: click all 13 buttons in a game: every click must place a mark.
//  [ ] TODO 3: win with a line of 3 AND a line of 4 in different directions; also fill 13 cells for "Draw!".
//  [ ] TODO 4: Human vs Smart AI (search depth 4).