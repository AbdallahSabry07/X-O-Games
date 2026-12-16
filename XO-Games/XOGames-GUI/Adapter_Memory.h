// =============================================================================
// Adapter_Memory.h  -  GUI adapter for #13 Memory Tic-Tac-Toe (3x3, marks hidden)   (group game)
// Checked against MemoryBoard.cpp:
//   board class  MemoryBoard           header MemoryBoard.h   (MemoryUI.h is the console UI: not needed)
//   players      'X' and 'O';  there is no smart AI (MemoryUI falls back to Random) -> not hooked up
//   hiding       get_display_matrix() replaces every non-blank cell by HIDDEN. BoardScreen already
//                draws get_display_matrix(), so marks stay hidden by themselves.
// =============================================================================
#pragma once
#include "AdapterHelpers.h"

#define MEMORY_READY 1     // TODO 0: set to 1 when the CHECKLIST at the bottom passes

#if MEMORY_READY
#include "MemoryBoard.h"

class MemoryAdapter : public GameAdapter<char> {
public:
    int rows() const override { return 3; }
    int cols() const override { return 3; }

    std::shared_ptr<bgf::Board<char>> make_board() const override {
        return std::make_shared<MemoryBoard>();
    }

    std::shared_ptr<bgf::Player<char>> make_player(int index, PlayerKind kind) const override {
        char sym = (index == 0) ? 'X' : 'O';
        std::string name = std::string("Player ") + sym;
        return build_player<char>(name, sym, kind);
    }

    // DONE: an occupied cell must look different from an empty one, whatever character HIDDEN is.
    //   empty            -> nothing   (the blank is read from a brand-new board, so no guessing)
    //   real 'X' / 'O'   -> shown as is (only happens after the game, see reveal_when_over)
    //   anything else    -> "?"      (the hidden mark)
    std::string cell_text(const char& value) const override {
        static const char blank = MemoryBoard().get_cell(0, 0);
        if (value == blank) return "";
        if (value == 'X' || value == 'O') return std::string(1, value);
        return "?";
    }

    // Show the real marks once the game is over so the players can check the result.
    // (Delete this line if you want them to stay hidden.)
    bool reveal_when_over() const override { return true; }
};

#define GUI_MEMORY screen_of<char, MemoryAdapter>()
#else
#define GUI_MEMORY nullptr
#endif

// CHECKLIST
//  [ ] TODO 1: place marks: each shows "?" and the previous ones stay "?".
//  [ ] TODO 2: click an occupied (hidden) cell: the status line says "Invalid move" and the turn does not change.
//  [ ] TODO 3: win and draw: the pop-up is right and the real X/O appear on the board.