// =============================================================================
// Adapter_Memory.h  -  GUI adapter for #11 Memory Tic-Tac-Toe (3x3, marks hidden)   (group game)
// =============================================================================
#pragma once
#include "AdapterHelpers.h"

#define MEMORY_READY 0     // TODO 0: change to 1 when this adapter is finished

#if MEMORY_READY
#include "MemoryBoard.h"                             // (MemoryUI.h is the console UI: not needed here)

class MemoryAdapter : public GameAdapter<char> {
public:
    int rows() const override { return 3; }
    int cols() const override { return 3; }

    std::shared_ptr<bgf::Board<char>> make_board() const override {
        return std::make_shared<MemoryBoard>();      // TODO 1: confirm the real board class name
    }

    std::shared_ptr<bgf::Player<char>> make_player(int index, PlayerKind kind) const override {
        char sym = (index == 0) ? 'X' : 'O';
        std::string name = std::string("Player ") + sym;
        return build_player<char>(name, sym, kind);  // TODO 2: add the smart AI class as a lambda, if any
    }

    // TODO 3: BoardScreen::refresh() already reads get_display_matrix(), so hidden marks stay hidden.
    //         Check which character your board shows for a hidden mark (e.g. '?'). If it is ' ' you
    //         cannot tell an occupied hidden cell from an empty one: override cell_text to return
    //         "?" for it.
};

#define GUI_MEMORY screen_of<char, MemoryAdapter>()
#else
#define GUI_MEMORY nullptr
#endif
