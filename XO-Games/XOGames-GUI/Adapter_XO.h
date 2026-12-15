// =============================================================================
// Adapter_XO.h  -  GUI adapter for Tic-Tac-Toe (the sample)   -- DONE
// Study this one first: every other adapter copies its shape.
// =============================================================================
#pragma once
#include "AdapterHelpers.h"
#include "XO_Game.h"

class XOAdapter : public GameAdapter<char> {
public:
    int rows() const override { return 3; }
    int cols() const override { return 3; }

    std::shared_ptr<bgf::Board<char>> make_board() const override {
        return std::make_shared<XOBoard>();
    }

    std::shared_ptr<bgf::Player<char>> make_player(int index, PlayerKind kind) const override {
        char sym = (index == 0) ? 'X' : 'O';
        std::string name = std::string("Player ") + sym;
        return build_player<char>(name, sym, kind,
            [=] { return std::make_shared<XOMinimaxPlayer>(name, sym); });
    }
    // click_to_move: not overridden -> the default places the player's own symbol. Nothing else needed.
};

#define GUI_XO screen_of<char, XOAdapter>()
