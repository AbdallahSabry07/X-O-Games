// =============================================================================
// Adapters.h
// -----------------------------------------------------------------------------
// One small adapter class per game. An adapter does NOT contain game rules;
// it only tells the GUI: board size, which cells exist, how to build the board
// and the players, and (if needed) how a mouse click becomes a Move.
//
// HOW TO WIRE A GAME (same steps every time):
//   1. Find the game's block below and change `#if 0` to `#if 1`.
//   2. Fix the #include line to the real header name of your game.
//   3. Fill the TODOs: board class name, rows/cols, symbols, smart AI class.
//   4. Open GUI_Main.cpp and replace that game's `nullptr` with
//         screen_of<char, TheAdapterName>()      (use <int, ...> for Numerical)
//   5. Build, start the game from the menu, and test: human vs human first,
//      then vs Random, then vs Smart AI.
//
// DONE:   #1 XO (the sample, used to test the whole pipeline)
// TODO:   the other 11 games, in the same order as the menu.
// =============================================================================
#pragma once
#include "BoardScreen.h"
#include <cstdlib>
#include <functional>
#include <optional>
#include <string>

// -----------------------------------------------------------------------------
// build_player: creates a Human / Random / Smart player so each adapter's
// make_player() stays a one-liner.
//   - make_smart builds the game's OWN smart AI class. If a game has no smart AI,
//     leave it out: the player silently becomes a Random one.
//   - Always write the type explicitly: build_player<char>(...) or build_player<int>(...)
// -----------------------------------------------------------------------------
template <typename T>
std::shared_ptr<bgf::Player<T>> build_player(
    const std::string& name, T symbol, PlayerKind kind,
    std::function<std::shared_ptr<bgf::Player<T>>()> make_smart = nullptr)
{
    switch (kind) {
    case PlayerKind::RANDOM:
        return std::make_shared<bgf::RandomPlayer<T>>(name, symbol);
    case PlayerKind::SMART:
        if (make_smart) return make_smart();
        return std::make_shared<bgf::RandomPlayer<T>>(name, symbol);   // no smart AI written for this game
    default:
        return std::make_shared<bgf::Player<T>>(name, symbol, bgf::PlayerType::HUMAN);
    }
}

// =============================================================================
// #1  XO (3x3)  -- DONE. Study this one: every other adapter copies its shape.
// =============================================================================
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
    // click_to_move: not overridden -> default places the player's own symbol. Nothing else needed.
};

// =============================================================================
// #2  SUS (3x3)
// =============================================================================
#if 0   // TODO: change to #if 1 when ready
#include "SUS.h"                                    // TODO 1: your teammate's real header name

class SUSAdapter : public GameAdapter<char> {
public:
    int rows() const override { return 3; }
    int cols() const override { return 3; }

    std::shared_ptr<bgf::Board<char>> make_board() const override {
        return std::make_shared<SUSBoard>();        // TODO 2: real board class name
    }

    std::shared_ptr<bgf::Player<char>> make_player(int index, PlayerKind kind) const override {
        // TODO 3: which symbols do the players use? Read the SUS rules and your teammate's
        //         board: if each player keeps ONE letter ('S' for player 1, 'U' for player 2)
        //         then the line below is right.
        char sym = (index == 0) ? 'S' : 'U';
        std::string name = (index == 0) ? "Player 1 (S)" : "Player 2 (U)";
        return build_player<char>(name, sym, kind);  // TODO 4: add the teammate's smart AI as a 4th argument, if one exists
    }

    // TODO 5: if the SUS board lets a player CHOOSE S or U on every turn, then the default click
    //         (own symbol) is wrong and this game needs the letter picker (a later block).
    //         Ask the teammate who wrote SUS which version they built.
};
#endif

// =============================================================================
// #3  Four-in-a-row (6 rows x 7 columns)
// =============================================================================
#if 0
#include "FourInRow.h"                              // TODO 1: real header name

class FourInRowAdapter : public GameAdapter<char> {
public:
    int rows() const override { return 6; }
    int cols() const override { return 7; }

    std::shared_ptr<bgf::Board<char>> make_board() const override {
        return std::make_shared<FourInRowBoard>();  // TODO 2: real board class name
    }

    std::shared_ptr<bgf::Player<char>> make_player(int index, PlayerKind kind) const override {
        char sym = (index == 0) ? 'X' : 'O';        // TODO 3: check the symbols your teammate's board uses
        std::string name = std::string("Player ") + sym;
        return build_player<char>(name, sym, kind);  // TODO 4: add the smart AI class as a lambda
    }

    // TODO 5 (the interesting part): the player clicks ANY cell of a column, but the mark must
    //   land on the LOWEST empty cell of that column.
    //   Steps:
    //     a) loop `row` from rows() - 1 (bottom) up to 0
    //     b) the first row where board.get_cell(row, c) is the blank character is the target
    //        (what is the blank char in YOUR board? ' ' ?)
    //     c) return bgf::Move<char>(row, c, who.get_symbol())
    //     d) if no empty cell was found the column is full -> return std::nullopt
    std::optional<bgf::Move<char>> click_to_move(int r, int c,
        const bgf::Player<char>& who, const bgf::Board<char>& board) override
    {
        // TODO 5: write the loop described above
        return std::nullopt;
    }
};
#endif

// =============================================================================
// #4  5 x 5 Tic-Tac-Toe
// =============================================================================
#if 0
#include "FiveByFiveTTT.h"

class FiveByFiveAdapter : public GameAdapter<char> {
public:
    int rows() const override { return 5; }         // TODO 1: fill rows
    int cols() const override { return 5; }         // TODO 2: fill cols

    std::shared_ptr<bgf::Board<char>> make_board() const override {
        return std::make_shared<FiveByFiveBoard>();
    }

    std::shared_ptr<bgf::Player<char>> make_player(int index, PlayerKind kind) const override {
        char sym = (index == 0) ? 'X' : 'O';
        std::string name = std::string("Player ") + sym;
        // TODO 3: copy the XO adapter's build_player call, but build YOUR FiveByFiveAI
        //         (constructor: FiveByFiveAI(name, symbol)).
        return build_player<char>(name, sym, kind /* , lambda creating FiveByFiveAI */);
    }
    // TODO 4: after the game, the status shows who won. Check one finished game by counting
    //         sequences yourself: this is also where we chase the "wrong winner name" question.
};
#endif

// =============================================================================
// #5  Word Tic-Tac-Toe (3x3)  -- needs the LETTER PICKER (a later block)
// =============================================================================
#if 0
#include "word.h"

class WordAdapter : public GameAdapter<char> {
public:
    int rows() const override { return 3; }
    int cols() const override { return 3; }

    std::shared_ptr<bgf::Board<char>> make_board() const override {
        return std::make_shared<WordBoard>();       // note: it loads dic.txt from the working directory
    }

    std::shared_ptr<bgf::Player<char>> make_player(int index, PlayerKind kind) const override {
        char sym = (index == 0) ? 'A' : 'B';        // the player's symbol is only an identity here;
        std::string name = (index == 0) ? "Player 1" : "Player 2";   // the LETTER is chosen per move
        // TODO 1: build your WordAI as the smart player (constructor: WordAI(name, symbol))
        return build_player<char>(name, sym, kind /* , lambda creating WordAI */);
    }

    // TODO 2: the move's symbol is the LETTER the human picked, not the player's symbol.
    //         The default click_to_move is therefore WRONG for this game.
    //         We will add the letter picker (A-Z buttons) in the next block, then override
    //         click_to_move to return bgf::Move<char>(r, c, picked_letter).
    // TODO 3: make sure dic.txt sits next to the .exe / in the project's working directory,
    //         otherwise WordBoard prints "File couldn't be opened" and no word is ever valid.
};
#endif

// =============================================================================
// #6  Misere Tic-Tac-Toe (3x3)
// =============================================================================
#if 0
#include "Misere.h"                                 // TODO 1: teammate's header

class MisereAdapter : public GameAdapter<char> {
public:
    int rows() const override { return 3; }
    int cols() const override { return 3; }

    std::shared_ptr<bgf::Board<char>> make_board() const override {
        return std::make_shared<MisereBoard>();     // TODO 2: real class name
    }

    std::shared_ptr<bgf::Player<char>> make_player(int index, PlayerKind kind) const override {
        char sym = (index == 0) ? 'X' : 'O';
        std::string name = std::string("Player ") + sym;
        return build_player<char>(name, sym, kind);  // TODO 3: add the teammate's smart AI, if any
    }
    // Nothing else: Misere uses is_lose() inside the board, and GameEngine already handles it,
    // so the status label will say who wins by itself.
};
#endif

// =============================================================================
// #7  Diamond Tic-Tac-Toe (5x5 grid in a diamond shape)
// =============================================================================
#if 0
#include "Diamond.h"                                // TODO 1

class DiamondAdapter : public GameAdapter<char> {
public:
    int rows() const override { return 5; }         // TODO 2: confirm the grid size your teammate used
    int cols() const override { return 5; }

    // TODO 3: which cells exist? In a 5x5 diamond a cell exists when its distance from the centre
    //         (2,2) is small enough. Try: |r - 2| + |c - 2| <= 2
    //         BUT compare with your teammate's board: the shape in the GUI must match the cells
    //         the board accepts. Test by clicking every cell.
    bool cell_exists(int r, int c) const override {
        return std::abs(r - 2) + std::abs(c - 2) <= 2;
    }

    std::shared_ptr<bgf::Board<char>> make_board() const override {
        return std::make_shared<DiamondBoard>();    // TODO 4: real class name
    }

    std::shared_ptr<bgf::Player<char>> make_player(int index, PlayerKind kind) const override {
        char sym = (index == 0) ? 'X' : 'O';
        std::string name = std::string("Player ") + sym;
        return build_player<char>(name, sym, kind);  // TODO 5: smart AI if any
    }
};
#endif

// =============================================================================
// #8  4 x 4 Tic-Tac-Toe (tokens MOVE: two clicks per turn)
// =============================================================================
#if 0
#include "FourByFour.h"                             // TODO 1

class FourByFourAdapter : public GameAdapter<char> {
private:
    std::optional<std::pair<int, int>> selected;    // the token chosen by the first click

public:
    int rows() const override { return 4; }
    int cols() const override { return 4; }

    std::shared_ptr<bgf::Board<char>> make_board() const override {
        return std::make_shared<FourByFourBoard>(); // TODO 2
    }

    std::shared_ptr<bgf::Player<char>> make_player(int index, PlayerKind kind) const override {
        char sym = (index == 0) ? 'X' : 'O';
        std::string name = std::string("Player ") + sym;
        return build_player<char>(name, sym, kind);  // TODO 3: smart AI if any
    }

    // TODO 4 (the interesting part): ONE move = TWO clicks.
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
        // TODO 4: write the two-click logic described above
        return std::nullopt;
    }
    // TODO 5 (optional polish): the board shows no hint after click 1; you could later
    //         highlight `selected` with a different text such as "[X]".
};
#endif

// =============================================================================
// #9  Pyramid Tic-Tac-Toe (rows of 1, 3 and 5 cells)
// =============================================================================
#if 0
#include "Pyramid.h"                                // TODO 1

class PyramidAdapter : public GameAdapter<char> {
public:
    int rows() const override { return 3; }
    int cols() const override { return 5; }

    // TODO 2: the pyramid is centred. Row 0 has only column 2, row 1 has columns 1..3,
    //         row 2 has columns 0..4. Each row adds one cell on each side, so the rule is
    //         |c - 2| <= r . Check it against your teammate's board indexing first.
    bool cell_exists(int r, int c) const override {
        return std::abs(c - 2) <= r;
    }

    std::shared_ptr<bgf::Board<char>> make_board() const override {
        return std::make_shared<PyramidBoard>();    // TODO 3
    }

    std::shared_ptr<bgf::Player<char>> make_player(int index, PlayerKind kind) const override {
        char sym = (index == 0) ? 'X' : 'O';
        std::string name = std::string("Player ") + sym;
        return build_player<char>(name, sym, kind);  // TODO 4
    }
};
#endif

// =============================================================================
// #10 Numerical Tic-Tac-Toe (3x3, cells are INT)  -- needs the NUMBER PICKER (later block)
// =============================================================================
#if 0
#include "Numerical.h"                              // TODO 1

class NumericalAdapter : public GameAdapter<int> {  // NOTE: <int>, not <char>
public:
    int rows() const override { return 3; }
    int cols() const override { return 3; }

    std::shared_ptr<bgf::Board<int>> make_board() const override {
        return std::make_shared<NumericalBoard>();  // TODO 2: real class name
    }

    std::shared_ptr<bgf::Player<int>> make_player(int index, PlayerKind kind) const override {
        // TODO 3: what is a player's "symbol" in YOUR Numerical game (an int)? Use the same values
        //         your own ConsoleUI/main used. Player 1 plays odd numbers, player 2 even numbers.
        int sym = (index == 0) ? 1 : 2;             // placeholder: replace with your real values
        std::string name = (index == 0) ? "Player 1 (odd)" : "Player 2 (even)";
        return build_player<int>(name, sym, kind);
    }

    // TODO 4: the move's symbol is the NUMBER the human picked (not the player's symbol), so the
    //         default click_to_move is wrong. The next block adds a number picker (1-9 buttons,
    //         used numbers disabled); then override click_to_move here.
    // cell_text: the default for int shows the number and an empty text for 0 (blank cell). Good.
};
#endif

// =============================================================================
// #11 Infinity Tic-Tac-Toe (3x3, oldest marks vanish)
// =============================================================================
#if 0
#include "Infinity.h"                               // TODO 1

class InfinityAdapter : public GameAdapter<char> {
public:
    int rows() const override { return 3; }
    int cols() const override { return 3; }

    std::shared_ptr<bgf::Board<char>> make_board() const override {
        return std::make_shared<InfinityBoard>();   // TODO 2
    }

    std::shared_ptr<bgf::Player<char>> make_player(int index, PlayerKind kind) const override {
        char sym = (index == 0) ? 'X' : 'O';
        std::string name = std::string("Player ") + sym;
        return build_player<char>(name, sym, kind);  // TODO 3
    }
    // Nothing else: refresh() redraws the whole board after every move, so a vanished mark
    // disappears from the screen automatically.
};
#endif

// =============================================================================
// #12 Memory Tic-Tac-Toe (3x3, marks are hidden after placing)
// =============================================================================
#if 0
#include "Memory.h"                                 // TODO 1

class MemoryAdapter : public GameAdapter<char> {
public:
    int rows() const override { return 3; }
    int cols() const override { return 3; }

    std::shared_ptr<bgf::Board<char>> make_board() const override {
        return std::make_shared<MemoryBoard>();     // TODO 2
    }

    std::shared_ptr<bgf::Player<char>> make_player(int index, PlayerKind kind) const override {
        char sym = (index == 0) ? 'X' : 'O';
        std::string name = std::string("Player ") + sym;
        return build_player<char>(name, sym, kind);  // TODO 3
    }

    // TODO 4: BoardScreen::refresh() already uses get_display_matrix(), so hidden marks stay
    //         hidden. Check what character your board shows for a hidden mark (e.g. '?').
    //         If it is ' ' you cannot tell an occupied hidden cell from an empty one: then
    //         override cell_text to show a symbol such as "?" for hidden marks.
};
#endif
