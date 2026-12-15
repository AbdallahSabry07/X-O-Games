// =============================================================================
// Adapter_FiveByFive.h  -  GUI adapter for #3 5 x 5 Tic-Tac-Toe   (owner: Student 2)
// =============================================================================
#pragma once
#include "AdapterHelpers.h"

#define FIVEBYFIVE_READY 0     // TODO 0: change to 1 when this adapter is finished

#if FIVEBYFIVE_READY
#include "FiveByFiveTTT.h"

class FiveByFiveAdapter : public GameAdapter<char> {
public:
    int rows() const override { return 5; }          // TODO 1: fill rows
    int cols() const override { return 5; }          // TODO 2: fill cols

    std::shared_ptr<bgf::Board<char>> make_board() const override {
        return std::make_shared<FiveByFiveBoard>();
    }

    std::shared_ptr<bgf::Player<char>> make_player(int index, PlayerKind kind) const override {
        char sym = (index == 0) ? 'X' : 'O';
        std::string name = std::string("Player ") + sym;
        // TODO 3: copy the build_player call from Adapter_XO.h, but create YOUR FiveByFiveAI
        //         (constructor: FiveByFiveAI(name, symbol)).
        return build_player<char>(name, sym, kind /* , lambda creating FiveByFiveAI */);
    }

    // TODO 4: play one finished game and count the sequences yourself, then compare with the name
    //         the pop-up announces. This is where we chase the "wrong winner name" question.
};

#define GUI_FIVEBYFIVE screen_of<char, FiveByFiveAdapter>()
#else
#define GUI_FIVEBYFIVE nullptr
#endif
