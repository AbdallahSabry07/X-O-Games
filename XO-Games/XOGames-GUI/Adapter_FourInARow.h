// =============================================================================
// Adapter_FourInARow.h  -  GUI adapter for #2 Four-in-a-row (6 x 7)   (owner: Student 1)
// =============================================================================
#pragma once
#include "AdapterHelpers.h"

#define FOURINAROW_READY 0     // TODO 0: change to 1 when this adapter is finished

#if FOURINAROW_READY
#include "FourInARow.h"

class FourInARowAdapter : public GameAdapter<char> {
public:
    int rows() const override { return 6; }
    int cols() const override { return 7; }

    std::shared_ptr<bgf::Board<char>> make_board() const override {
        return std::make_shared<FourInARowBoard>();  // TODO 1: confirm the real board class name
    }

    std::shared_ptr<bgf::Player<char>> make_player(int index, PlayerKind kind) const override {
        char sym = (index == 0) ? 'X' : 'O';         // TODO 2: confirm the symbols your board uses
        std::string name = std::string("Player ") + sym;
        return build_player<char>(name, sym, kind);  // TODO 3: add the smart AI class as a lambda, if any
    }

    // TODO 4 (the interesting part): the player clicks ANY cell of a column, but the mark must
    //   land on the LOWEST empty cell of that column.
    //   a) loop `row` from rows() - 1 (bottom) up to 0
    //   b) the first row where board.get_cell(row, c) is the blank character is the target
    //      (what is the blank char in YOUR board? ' ' ?)
    //   c) return bgf::Move<char>(row, c, who.get_symbol())
    //   d) if no empty cell was found the column is full -> return std::nullopt
    std::optional<bgf::Move<char>> click_to_move(int r, int c,
        const bgf::Player<char>& who, const bgf::Board<char>& board) override
    {
        // TODO 4: write the loop described above
        return std::nullopt;
    }
};

#define GUI_FOURINAROW screen_of<char, FourInARowAdapter>()
#else
#define GUI_FOURINAROW nullptr
#endif
