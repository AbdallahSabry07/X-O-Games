// =============================================================================
// Adapter_Numerical.h  -  GUI adapter for #9 Numerical Tic-Tac-Toe (3x3, INT cells)   (group game)
// Checked against NumericalBoard.cpp:
//   board class  NumericalBoard        header NumericalBoard.h
//   AI class     NumericalPlayer(name, symbol)   (the console UI never used it, but it works)
//   players      symbols 1 (odd numbers) and 2 (even numbers) - the board reads these to decide who
//                won, and update_board() rejects a number of the wrong parity or one already used.
//   the move     carries the NUMBER the human picked, not the player's symbol.
// =============================================================================
#pragma once
#include "AdapterHelpers.h"

#define NUMERICAL_READY 1     // TODO 0: set to 1 when the CHECKLIST at the bottom passes

#if NUMERICAL_READY
#include "NumericalBoard.h"      // if "NumericalPlayer" is not found, find the header that declares it and include that too

class NumericalAdapter : public GameAdapter<int> {   // NOTE: <int>, not <char>
public:
    int rows() const override { return 3; }
    int cols() const override { return 3; }

    std::shared_ptr<bgf::Board<int>> make_board() const override {
        return std::make_shared<NumericalBoard>();
    }

    std::shared_ptr<bgf::Player<int>> make_player(int index, PlayerKind kind) const override {
        int sym = (index == 0) ? 1 : 2;              // DONE: same as NumericalUI (1 = odd player, 2 = even player)
        std::string name = (index == 0) ? "Player 1 (odd)" : "Player 2 (even)";
        return build_player<int>(name, sym, kind,
            [=] { return std::make_shared<NumericalPlayer>(name, sym); });
    }

    // Number picker 1-9. A button is enabled only if the number has the current player's parity
    // AND is not already on the board (the same rules as NumericalUI::getAvailableNumbers).
    std::vector<int> picker_values() const override {
        return { 1, 2, 3, 4, 5, 6, 7, 8, 9 };
    }
    std::string picker_name() const override { return "number"; }
    bool picker_enabled(const int& value, const bgf::Player<int>& who,
        const bgf::Board<int>& board) const override
    {
        bool odd_player = (who.get_symbol() == 1);
        if ((value % 2 == 1) != odd_player) return false;     // wrong parity for this player
        for (const auto& row : board.get_board_matrix())
            for (int cell : row)
                if (cell == value) return false;              // already used
        return true;
    }
    // cell_text: the default for int shows the number and nothing for 0 (blank). Good.
};

#define GUI_NUMERICAL screen_of<int, NumericalAdapter>()
#else
#define GUI_NUMERICAL nullptr
#endif

// CHECKLIST
//  [ ] TODO 1: Human vs Human: Player 1 can only press 1,3,5,7,9; Player 2 only 2,4,6,8; a used number turns grey.
//  [ ] TODO 2: make a line summing to 15 (e.g. 8-2-5 as in the assignment): the pop-up names the player who placed the last number.
//  [ ] TODO 3: fill the board with no 15 -> "Draw!".
//  [ ] TODO 4: Human vs Smart AI. NumericalPlayer's search depth is MAX_DEPTH in NumericalBoard.h: lower it if the first move is slow.