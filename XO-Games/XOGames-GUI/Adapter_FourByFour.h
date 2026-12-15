// =============================================================================
// Adapter_FourByFour.h  -  GUI adapter for #7 4 x 4 Tic-Tac-Toe (tokens MOVE)   (owner: Student 4)
// One move = TWO clicks (pick a token, then pick the destination).
// =============================================================================
#pragma once
#include "AdapterHelpers.h"
#include <utility>

#define FOURBYFOUR_READY 0     // TODO 0: change to 1 when this adapter is finished

#if FOURBYFOUR_READY
#include "FourxFourTTT.h"

class FourByFourAdapter : public GameAdapter<char> {
private:
    std::optional<std::pair<int, int>> selected;     // the token chosen by the first click

public:
    int rows() const override { return 4; }
    int cols() const override { return 4; }

    std::shared_ptr<bgf::Board<char>> make_board() const override {
        return std::make_shared<FourByFourBoard>();  // TODO 1: confirm the real board class name
    }

    std::shared_ptr<bgf::Player<char>> make_player(int index, PlayerKind kind) const override {
        char sym = (index == 0) ? 'X' : 'O';
        std::string name = std::string("Player ") + sym;
        return build_player<char>(name, sym, kind);  // TODO 2: add the smart AI class as a lambda, if any
    }

    // TODO 3 (the interesting part): ONE move = TWO clicks.
    //   Click 1: the clicked cell holds one of the current player's tokens
    //            (board.get_cell(r, c) == who.get_symbol())  -> remember it in `selected`,
    //            return std::nullopt (the move is not complete yet).
    //   Click 2: if `selected` has a value ->
    //            build bgf::Move<char>(r, c, who.get_symbol(), selected->first, selected->second)
    //            (the 5-argument constructor stores the ORIGIN), clear `selected`, return the move.
    //   Extra: if click 2 is on another own token, just change the selection instead.
    std::optional<bgf::Move<char>> click_to_move(int r, int c,
        const bgf::Player<char>& who, const bgf::Board<char>& board) override
    {
        // TODO 3: write the two-click logic described above
        return std::nullopt;
    }
    // TODO 4 (optional polish): the board shows no hint after click 1; you could highlight
    //         `selected` with a different text such as "[X]" by overriding cell_text.
};

#define GUI_FOURBYFOUR screen_of<char, FourByFourAdapter>()
#else
#define GUI_FOURBYFOUR nullptr
#endif
