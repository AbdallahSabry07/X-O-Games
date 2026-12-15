// =============================================================================
// Adapter_Infinity.h  -  GUI adapter for #10 Infinity Tic-Tac-Toe (3x3, oldest marks vanish)   (group game)
// =============================================================================
#pragma once
#include "AdapterHelpers.h"

#define INFINITY_READY 0     // TODO 0: change to 1 when this adapter is finished

#if INFINITY_READY
#include "Infinity.h"                                // TODO 1: you did not tell me this header's name: fix it

class InfinityAdapter : public GameAdapter<char> {
public:
    int rows() const override { return 3; }
    int cols() const override { return 3; }

    std::shared_ptr<bgf::Board<char>> make_board() const override {
        return std::make_shared<InfinityBoard>();    // TODO 2: confirm the real board class name
    }

    std::shared_ptr<bgf::Player<char>> make_player(int index, PlayerKind kind) const override {
        char sym = (index == 0) ? 'X' : 'O';
        std::string name = std::string("Player ") + sym;
        return build_player<char>(name, sym, kind);  // TODO 3: add the smart AI class as a lambda, if any
    }
    // Nothing else: refresh() redraws the whole board after every move, so a vanished mark
    // disappears from the screen automatically.
};

#define GUI_INFINITY screen_of<char, InfinityAdapter>()
#else
#define GUI_INFINITY nullptr
#endif
