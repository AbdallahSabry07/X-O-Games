// =============================================================================
// Adapter_Pyramid.h  -  GUI adapter for #8 Pyramid Tic-Tac-Toe (rows of 1, 3, 5)   (owner: Student 4)
// =============================================================================
#pragma once
#include "AdapterHelpers.h"
#include <cstdlib>

#define PYRAMID_READY 0     // TODO 0: change to 1 when this adapter is finished

#if PYRAMID_READY
#include "pyramid.h"

class PyramidAdapter : public GameAdapter<char> {
public:
    int rows() const override { return 3; }
    int cols() const override { return 5; }

    // TODO 1: the pyramid is centred. Row 0 has only column 2, row 1 has columns 1..3, row 2 has
    //         columns 0..4: each row adds one cell on each side, so the rule is |c - 2| <= r.
    //         Check it against how YOUR board indexes the cells before trusting it.
    bool cell_exists(int r, int c) const override {
        return std::abs(c - 2) <= r;
    }

    std::shared_ptr<bgf::Board<char>> make_board() const override {
        return std::make_shared<PyramidBoard>();     // TODO 2: confirm the real board class name
    }

    std::shared_ptr<bgf::Player<char>> make_player(int index, PlayerKind kind) const override {
        char sym = (index == 0) ? 'X' : 'O';
        std::string name = std::string("Player ") + sym;
        return build_player<char>(name, sym, kind);  // TODO 3: add the smart AI class as a lambda, if any
    }
};

#define GUI_PYRAMID screen_of<char, PyramidAdapter>()
#else
#define GUI_PYRAMID nullptr
#endif
