// =============================================================================
// Adapter_SUS.h  -  GUI adapter for #1 SUS (3x3)      (owner: Student 1)
// Checked against SUS.cpp:
//   board class  SUSboard   (small "b"!)        header SUS.h
//   players      the player's symbol IS the letter: player 1 = 'S', player 2 = 'U'.
//                SUSboard::player_index() tests for 'S' and calculate_points() gives the point to the
//                player whose letter was placed, exactly like SUSConsole::setup_players().
//                The letter is fixed per player, so there is NO value picker.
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
        return std::make_shared<SUSboard>();
    }

    std::shared_ptr<bgf::Player<char>> make_player(int index, PlayerKind kind) const override {
        char sym = (index == 0) ? 'S' : 'U';         // fixed letters, same as the console (S first, U second)
        std::string name = (index == 0) ? "Player 1 (S)" : "Player 2 (U)";
        return build_player<char>(name, sym, kind);  // no smart AI class exists yet (see above)
    }

    // No picker: the default click_to_move places the current player's own letter.
};

#define GUI_SUS screen_of<char, SUSAdapter>()
#else
#define GUI_SUS nullptr
#endif

// CHECKLIST (play each, then set SUS_READY to 1)
//  [ ] TODO 1: open SUS.h: BLANK must be ' ' (otherwise empty cells show that character).
//  [ ] TODO 2: Human vs Human: click a cell -> P1 places S, then P2 places U, alternating.
//  [ ] TODO 3: fill the board; the pop-up must name the player with more S-U-S (or "Draw!").
//  [ ] TODO 4: Human vs Random works. (Smart AI = Random until SUSPlayerAI is written.)