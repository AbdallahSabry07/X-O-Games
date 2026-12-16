// =============================================================================
// Adapter_SUS.h  -  GUI adapter for #1 SUS (3x3)      (owner: Student 1)
// Checked against SUS.cpp:
//   board class  SUSboard   (small "b"!)        header SUS.h
//   players      symbols '1' and '2'  (SUSboard::player_index() tests for '1'; the S/U letter is
//                chosen per MOVE, so it is NOT the player's symbol)
//   smart AI     SUSPlayerAI is an unfinished stub (empty functions) -> NOT hooked up.
//                "Smart AI" in the menu silently becomes a Random player.
// =============================================================================
#pragma once
#include "AdapterHelpers.h"

#define SUS_READY 1     // TODO 0: set to 1 when the CHECKLIST at the bottom of this file passes

#if SUS_READY
#include "SUS.h"

class SUSAdapter : public GameAdapter<char> {
public:
    int rows() const override { return 3; }
    int cols() const override { return 3; }

    std::shared_ptr<bgf::Board<char>> make_board() const override {
        return std::make_shared<SUSboard>();         // DONE: the class is SUSboard, not SUSBoard
    }

    std::shared_ptr<bgf::Player<char>> make_player(int index, PlayerKind kind) const override {
        char sym = (index == 0) ? '1' : '2';         // DONE: must be '1' / '2' like SUSConsole (NOT 'S'/'U')
        std::string name = (index == 0) ? "Player 1" : "Player 2";
        return build_player<char>(name, sym, kind);  // no smart AI class exists yet (see above)
    }

    // The human chooses S or U on every move: BoardScreen draws two buttons [S] [U] under the
    // board. Click one, then click a cell. The default click_to_move uses the picked letter.
    std::vector<char> picker_values() const override { return { 'S', 'U' }; }
    std::string picker_name() const override { return "letter"; }
};

#define GUI_SUS screen_of<char, SUSAdapter>()
#else
#define GUI_SUS nullptr
#endif

// CHECKLIST (play each, then set SUS_READY to 1)
//  [ ] TODO 1: open SUS.h: BLANK must be ' ' (otherwise empty cells show that character).
//  [ ] TODO 2: Human vs Human: pick S, click a cell -> the letter appears; the pick resets each turn.
//  [ ] TODO 3: fill the board; the pop-up must name the player with more S-U-S (or "Draw!").
//  [ ] TODO 4: Human vs Random works. (Smart AI = Random until SUSPlayerAI is written.)