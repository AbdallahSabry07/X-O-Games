// =============================================================================
// Adapter_Misere.h  -  GUI adapter for #5 Misere Tic-Tac-Toe (3x3)   (owner: Student 3)
// =============================================================================
#pragma once
#include "AdapterHelpers.h"

#define MISERE_READY 0     // TODO 0: change to 1 when this adapter is finished

#if MISERE_READY
#include "misere.h"

class MisereAdapter : public GameAdapter<char> {
public:
    int rows() const override { return 3; }
    int cols() const override { return 3; }

    std::shared_ptr<bgf::Board<char>> make_board() const override {
        return std::make_shared<MisereBoard>();      // TODO 1: confirm the real board class name
    }

    std::shared_ptr<bgf::Player<char>> make_player(int index, PlayerKind kind) const override {
        char sym = (index == 0) ? 'X' : 'O';
        std::string name = std::string("Player ") + sym;
        return build_player<char>(name, sym, kind);  // TODO 2: add the smart AI class as a lambda, if any
    }
    // Nothing else: Misere uses is_lose() inside the board and GameEngine already handles it,
    // so the pop-up names the right winner by itself. TODO 3: play a game where X completes a
    // line and check that O is announced as the winner.
};

#define GUI_MISERE screen_of<char, MisereAdapter>()
#else
#define GUI_MISERE nullptr
#endif
