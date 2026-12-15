// =============================================================================
// Adapter_Word.h  -  GUI adapter for #4 Word Tic-Tac-Toe (3x3)   (owner: Student 2)
// NEEDS THE LETTER PICKER (a later block) before it is fully playable.
// =============================================================================
#pragma once
#include "AdapterHelpers.h"

#define WORD_READY 0     // TODO 0: change to 1 when this adapter is finished

#if WORD_READY
#include "word.h"

class WordAdapter : public GameAdapter<char> {
public:
    int rows() const override { return 3; }
    int cols() const override { return 3; }

    std::shared_ptr<bgf::Board<char>> make_board() const override {
        return std::make_shared<WordBoard>();        // loads dic.txt from the working directory
    }

    std::shared_ptr<bgf::Player<char>> make_player(int index, PlayerKind kind) const override {
        char sym = (index == 0) ? 'A' : 'B';         // only an identity here: the LETTER is chosen per move
        std::string name = (index == 0) ? "Player 1" : "Player 2";
        // TODO 1: create YOUR WordAI as the smart player (constructor: WordAI(name, symbol))
        return build_player<char>(name, sym, kind /* , lambda creating WordAI */);
    }

    // TODO 2: the move's symbol is the LETTER the human picked, not the player's symbol, so the
    //         default click_to_move is WRONG for this game. The next block adds the letter picker
    //         (A-Z buttons); then override click_to_move to return bgf::Move<char>(r, c, picked_letter).
    // TODO 3: dic.txt must be in the program's WORKING DIRECTORY (Visual Studio: the project folder;
    //         running the .exe directly: next to the .exe). If missing, no word is ever valid and
    //         the GUI shows no error message.
};

#define GUI_WORD screen_of<char, WordAdapter>()
#else
#define GUI_WORD nullptr
#endif
