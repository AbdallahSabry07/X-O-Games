// =============================================================================
// Adapter_Diamond.h  -  GUI adapter for #6 Diamond Tic-Tac-Toe (7x7 diamond)   (owner: Student 3)
// UPDATED for the 7x7 board of the assignment picture: rows of 1, 3, 5, 7, 5, 3, 1 cells
// (25 playable cells, centre = (3,3)).
//   board class  DiamondBoard           header diamond.h
//   AI class     DiamondMinimaxPlayer(name, symbol)
//   symbols      'X' and 'O'
//   shape        cell_exists below MUST be the same rule as your new DiamondBoard constructor:
//                the buttons are drawn only where the board accepts a mark.
// =============================================================================
#pragma once
#include "AdapterHelpers.h"
#include <cstdlib>

#define DIAMOND_READY 1     // TODO 0: set to 1 when the CHECKLIST at the bottom passes

#if DIAMOND_READY
#include "diamond.h"

class DiamondAdapter : public GameAdapter<char> {
public:
    static constexpr int SIZE = 7;          // 7 x 7 grid
    static constexpr int CENTRE = 3;        // the middle cell is (3, 3)

    int rows() const override { return SIZE; }
    int cols() const override { return SIZE; }

    // A cell exists when it is close enough to the centre: |r-3| + |c-3| <= 3.
    // TODO 1: open your new DiamondBoard constructor and check that it uses the same formula
    //         (the old 5x5 version used |i-2| + |j-2| <= 2). If yours differs, change this line.
    bool cell_exists(int r, int c) const override {
        return std::abs(r - CENTRE) + std::abs(c - CENTRE) <= CENTRE;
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
//  [ ] TODO 2: the board on screen is a diamond with rows of 1, 3, 5, 7, 5, 3, 1 buttons.
//  [ ] TODO 3: click all 25 buttons in one game: every click must place a mark (a dead button = the
//              formula above and your board disagree).
//  [ ] TODO 4: win with a line of 3 AND a line of 4 in different directions; fill all 25 cells for "Draw!"
//              (check the draw count in diamond.cpp: the old code used n_moves == 13).
//  [ ] TODO 5: Human vs Smart AI. The old AI searched depth 4 and valued the centre (2,2): with 7x7 the
//              centre is (3,3) and there are 25 cells, so update that in diamond.cpp or the AI will be weak/slow.