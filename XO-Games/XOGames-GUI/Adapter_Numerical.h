// =============================================================================
// Adapter_Numerical.h  -  GUI adapter for #9 Numerical Tic-Tac-Toe (3x3, INT cells)   (group game)
// NEEDS THE NUMBER PICKER (a later block) before it is fully playable.
// =============================================================================
#pragma once
#include "AdapterHelpers.h"

#define NUMERICAL_READY 0     // TODO 0: change to 1 when this adapter is finished

#if NUMERICAL_READY
#include "NumericalBoard.h"                          // (NumericalUI.h is the console UI: not needed here)

class NumericalAdapter : public GameAdapter<int> {   // NOTE: <int>, not <char>
public:
    int rows() const override { return 3; }
    int cols() const override { return 3; }

    std::shared_ptr<bgf::Board<int>> make_board() const override {
        return std::make_shared<NumericalBoard>();   // TODO 1: confirm the real board class name
    }

    std::shared_ptr<bgf::Player<int>> make_player(int index, PlayerKind kind) const override {
        // TODO 2: what is a player's "symbol" (an int) in YOUR Numerical game? Use the same values
        //         your own console main/UI used. Player 1 plays odd numbers, player 2 even numbers.
        int sym = (index == 0) ? 1 : 2;              // placeholder: replace with the real values
        std::string name = (index == 0) ? "Player 1 (odd)" : "Player 2 (even)";
        return build_player<int>(name, sym, kind);   // TODO 3: add a smart AI lambda if you have one
    }

    // TODO 4: the move's symbol is the NUMBER the human picked (not the player's symbol), so the
    //         default click_to_move is wrong. The next block adds a number picker (1-9 buttons,
    //         used numbers disabled); then override click_to_move here.
    // cell_text: the default for int shows the number, and nothing for 0 (a blank cell). Good.
};

#define GUI_NUMERICAL screen_of<int, NumericalAdapter>()
#else
#define GUI_NUMERICAL nullptr
#endif
