// =============================================================================
// Adapter_Pyramid.h  -  GUI adapter for #8 Pyramid Tic-Tac-Toe (rows of 1, 3, 5)   (owner: Student 4)
// Checked against pyramid.cpp:
//   board class  PyramidBoard          header pyramid.h
//   AI class     PyramidMinimaxPlayer(name, symbol)
//   symbols      'X' and 'O'
//   shape        3 rows x 5 columns. The constructor blocks row 0 except column 2 and row 1 except
//                columns 1..3, i.e. a cell exists when |c - 2| <= r (VERIFIED, same rule below).
// =============================================================================
#pragma once
#include "AdapterHelpers.h"
#include <cstdlib>

#define PYRAMID_READY 1     // TODO 0: set to 1 when the CHECKLIST at the bottom passes

#if PYRAMID_READY
#include "pyramid.h"

class PyramidAdapter : public GameAdapter<char> {
public:
    int rows() const override { return 3; }
    int cols() const override { return 5; }

    bool cell_exists(int r, int c) const override {
        return std::abs(c - 2) <= r;
    }

    std::shared_ptr<bgf::Board<char>> make_board() const override {
        return std::make_shared<PyramidBoard>();
    }

    std::shared_ptr<bgf::Player<char>> make_player(int index, PlayerKind kind) const override {
        char sym = (index == 0) ? 'X' : 'O';
        std::string name = std::string("Player ") + sym;
        return build_player<char>(name, sym, kind,
            [=] { return std::make_shared<PyramidMinimaxPlayer>(name, sym); });
    }
};

#define GUI_PYRAMID screen_of<char, PyramidAdapter>()
#else
#define GUI_PYRAMID nullptr
#endif

// CHECKLIST
//  [ ] TODO 1: open pyramid.h: BLANK must be ' '.
//  [ ] TODO 2: 1 + 3 + 5 = 9 buttons, centred like the assignment picture.
//  [ ] TODO 3: win with the bottom row, a column and a diagonal (the pyramid's lines are in winningCombinations).
//  [ ] TODO 4: fill all 9 cells for "Draw!"; Human vs Smart AI.