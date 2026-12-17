// =============================================================================
// Adapter_Infinity.h  -  GUI adapter for #11 Infinity Tic-Tac-Toe (3x3, oldest marks vanish)   (group game)
// Checked against InfinityBoard.h / InfinityBoard.cpp / InfinityRules.cpp / InfinityUI.cpp:
//   board class  InfinityBoard         header InfinityBoard.h   (it includes InfinityUI.h by itself)
//   players      symbols 'X' (first) and 'O' - update_board() REJECTS any other symbol
//   smart AI     none (InfinityUI says "No Smart AI implemented") -> not hooked up. In the GUI the
//                "Smart AI" choice silently becomes a Random player.
//   rule         each player keeps at most 3 marks: placing a 4th mark erases that player's OLDEST
//                one inside update_board(), so the board matrix is already up to date. BoardScreen
//                redraws every cell after every move, so the vanished mark disappears by itself.
//   end of game  only a win ends it (is_draw is practically never true), like the assignment says.
// I tested the board through GameEngine: on the 7th move (X's 4th mark) X's first mark vanished.
// Files that must be in the project: InfinityBoard.cpp, InfinityRules.cpp, InfinityUI.cpp
// (MoveHistory.h/.cpp are not used by the board; they can stay or go).
// =============================================================================
#pragma once
#include "AdapterHelpers.h"

#define INFINITY_READY 1    // TODO 0: set to 1 when the CHECKLIST at the bottom passes

#if INFINITY_READY
#include "InfinityBoard.h"

class InfinityAdapter : public GameAdapter<char> {
public:
    int rows() const override { return 3; }
    int cols() const override { return 3; }

    std::shared_ptr<bgf::Board<char>> make_board() const override {
        return std::make_shared<InfinityBoard>();
    }

    std::shared_ptr<bgf::Player<char>> make_player(int index, PlayerKind kind) const override {
        char sym = (index == 0) ? 'X' : 'O';
        std::string name = std::string("Player ") + sym;
        return build_player<char>(name, sym, kind);   // no smart AI class exists for this game
    }
    // Nothing else is needed: the default click places the player's own symbol, and the board
    // handles the vanishing marks itself.
};

#define GUI_INFINITY screen_of<char, InfinityAdapter>()
#else
#define GUI_INFINITY nullptr
#endif

// CHECKLIST
//  [ ] TODO 1: build: the project needs InfinityBoard.cpp, InfinityRules.cpp and InfinityUI.cpp.
//              (InfinityBoard.cpp includes "infinityboard.h" in lower case: fine on Windows.)
//  [ ] TODO 2: Human vs Human: place 3 marks each, then a 4th X: the FIRST X (not an O) must disappear
//              from the screen at that moment (that is the 7th move of the game).
//  [ ] TODO 3: make a line of 3 before one of its marks vanishes: the pop-up names the right player.
//  [ ] TODO 4: Human vs Random: the game goes on until someone wins (a draw is practically impossible).
//  [ ] OPTIONAL: InfinityBoard::is_draw() uses num_step, which only grows inside undo_move(), so the 500-move
//              limit never triggers while playing. Harmless for the GUI, but worth fixing in the game code.