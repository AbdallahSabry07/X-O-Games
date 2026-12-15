// =============================================================================
// Adapter_SUS.h  -  GUI adapter for #1 SUS (3x3)      (suggested owner: Student 1)
// =============================================================================
#pragma once
#include "AdapterHelpers.h"

#define SUS_READY 0     // TODO 0: change to 1 when this adapter is finished

#if SUS_READY
#include "SUS.h"

class SUSAdapter : public GameAdapter<char> {
public:
    int rows() const override { return 3; }
    int cols() const override { return 3; }

    std::shared_ptr<bgf::Board<char>> make_board() const override {
        return std::make_shared<SUSBoard>();        // TODO 1: confirm the real board class name in SUS.h
    }

    std::shared_ptr<bgf::Player<char>> make_player(int index, PlayerKind kind) const override {
        // TODO 2: which symbols do the players use? Read the SUS rules and your board:
        //         if each player keeps ONE letter ('S' for player 1, 'U' for player 2)
        //         the two lines below are right.
        char sym = (index == 0) ? 'S' : 'U';
        std::string name = (index == 0) ? "Player 1 (S)" : "Player 2 (U)";
        // TODO 3: if SUS has a smart AI class, add it as the 4th argument, like Adapter_XO.h does.
        return build_player<char>(name, sym, kind);
    }

    // TODO 4: if your SUS board lets a player CHOOSE S or U on every turn, the default click
    //         (own symbol) is wrong and this game needs the letter picker (a later block).
};

#define GUI_SUS screen_of<char, SUSAdapter>()
#else
#define GUI_SUS nullptr
#endif
