// =============================================================================
// Adapter_Word.h  -  GUI adapter for #4 Word Tic-Tac-Toe (3x3)   (owner: Student 2)
// Checked against word.cpp:
//   board class  WordBoard      header word.h        (reads "dic.txt" in its constructor)
//   AI class     WordAI(name, symbol[, max_depth])
//   players      symbols 'A' and 'B' (only an identity, like WordUI). The LETTER is chosen per move.
//   win          WordBoard::is_win ignores the player: any valid word on the board makes the player
//                who just moved the winner (engine logic), which is the correct rule.
// =============================================================================
#pragma once
#include "AdapterHelpers.h"
#include <fstream>

#define WORD_READY 1     // TODO 0: set to 1 when the CHECKLIST at the bottom passes

#if WORD_READY
#include "word.h"

class WordAdapter : public GameAdapter<char> {
public:
    int rows() const override { return 3; }
    int cols() const override { return 3; }

    std::shared_ptr<bgf::Board<char>> make_board() const override {
        // WordBoard prints to std::cout when dic.txt is missing, and a GUI has no console, so
        // the player would see NOTHING and no word would ever win. Warn with a message box.
        std::ifstream probe("dic.txt");
        if (!probe.is_open())
            MessageBoxA(nullptr, "dic.txt was not found in the working directory.\n"
                "No word will ever be accepted.\n"
                "(Visual Studio: put it in the project folder; running the .exe: next to the .exe.)",
                "Word Tic-Tac-Toe", MB_OK | MB_ICONWARNING);
        return std::make_shared<WordBoard>();
    }

    std::shared_ptr<bgf::Player<char>> make_player(int index, PlayerKind kind) const override {
        char sym = (index == 0) ? 'A' : 'B';         // same identities as WordUI::setup_players
        std::string name = (index == 0) ? "Player 1" : "Player 2";
        return build_player<char>(name, sym, kind,
            [=] { return std::make_shared<WordAI>(name, sym); });
    }

    // The human picks a letter A-Z (26 buttons under the board), then clicks a cell.
    // The default click_to_move builds Move(r, c, picked_letter).
    std::vector<char> picker_values() const override {
        std::vector<char> v;
        for (char ch = 'A'; ch <= 'Z'; ++ch) v.push_back(ch);
        return v;
    }
    std::string picker_name() const override { return "letter"; }
};

#define GUI_WORD screen_of<char, WordAdapter>()
#else
#define GUI_WORD nullptr
#endif

// CHECKLIST
//  [ ] TODO 1: open word.h: BLANK must be ' ' (WordAI compares cells with ' ').
//  [ ] TODO 2: dic.txt must be UPPERCASE, one word per line: the board stores letters in uppercase.
//  [ ] TODO 3: Human vs Human: pick C, click a cell, then A and T on a line: the pop-up names the player who completed it.
//  [ ] TODO 4: fill the board with no word -> "Draw!".
//  [ ] TODO 5: Human vs Smart AI: WordAI tries 26 letters per cell, so a high default depth in word.h can be very slow.