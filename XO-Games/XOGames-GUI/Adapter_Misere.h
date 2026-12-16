// =============================================================================
// Adapter_Misere.h  -  GUI adapter for #5 Misere Tic-Tac-Toe (3x3)   (owner: Student 3)
// Checked against misere.cpp:
//   board class  MisereBoard         header misere.h
//   AI class     MisereMinimaxPlayer(name, symbol)
//   symbols      'X' and 'O'
//   rules        is_win() is always false; is_lose(player) = the player completed a line. GameEngine
//                already turns is_lose(active) into "<opponent> wins!", so nothing special is needed.
// =============================================================================
#pragma once
#include "AdapterHelpers.h"

#define MISERE_READY 1     // TODO 0: set to 1 when the CHECKLIST at the bottom passes

#if MISERE_READY
#include "misere.h"

class MisereAdapter : public GameAdapter<char> {
public:
    int rows() const override { return 3; }
    int cols() const override { return 3; }

    std::shared_ptr<bgf::Board<char>> make_board() const override {
        return std::make_shared<MisereBoard>();
    }

    std::shared_ptr<bgf::Player<char>> make_player(int index, PlayerKind kind) const override {
        char sym = (index == 0) ? 'X' : 'O';
        std::string name = std::string("Player ") + sym;
        return build_player<char>(name, sym, kind,
            [=] { return std::make_shared<MisereMinimaxPlayer>(name, sym); });
    }
};

#define GUI_MISERE screen_of<char, MisereAdapter>()
#else
#define GUI_MISERE nullptr
#endif

// CHECKLIST
//  [ ] TODO 1: open misere.h: BLANK must be ' '.
//  [ ] TODO 2: play a game where X completes a line: the pop-up must say that O wins (and vice versa).
//  [ ] TODO 3: fill the board with no line -> "Draw!".
//  [ ] TODO 4: Human vs Smart AI: it should never complete a line voluntarily.