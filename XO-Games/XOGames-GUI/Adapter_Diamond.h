// =============================================================================
// Adapter_Diamond.h  -  GUI adapter for #6 Diamond Tic-Tac-Toe (5x5 diamond)   (owner: Student 3)
// =============================================================================
#pragma once
#include "AdapterHelpers.h"
#include <cstdlib>

#define DIAMOND_READY 0     // TODO 0: change to 1 when this adapter is finished

#if DIAMOND_READY
#include "diamond.h"

class DiamondAdapter : public GameAdapter<char> {
public:
    int rows() const override { return 5; }          // TODO 1: confirm the grid size your board uses
    int cols() const override { return 5; }

    // TODO 2: which cells exist? In a 5x5 diamond a cell exists when it is close enough to the
    //         centre (2,2). Try |r - 2| + |c - 2| <= 2, BUT compare with your board: the shape on
    //         screen must match the cells the board accepts. Test by clicking every cell.
    bool cell_exists(int r, int c) const override {
        return std::abs(r - 2) + std::abs(c - 2) <= 2;
    }

    std::shared_ptr<bgf::Board<char>> make_board() const override {
        return std::make_shared<DiamondBoard>();     // TODO 3: confirm the real board class name
    }

    std::shared_ptr<bgf::Player<char>> make_player(int index, PlayerKind kind) const override {
        char sym = (index == 0) ? 'X' : 'O';
        std::string name = std::string("Player ") + sym;
        return build_player<char>(name, sym, kind);  // TODO 4: add the smart AI class as a lambda, if any
    }
};

#define GUI_DIAMOND screen_of<char, DiamondAdapter>()
#else
#define GUI_DIAMOND nullptr
#endif
