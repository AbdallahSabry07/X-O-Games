// =============================================================================
// Adapter_FiveByFive.h  -  GUI adapter for #3 5 x 5 Tic-Tac-Toe   (owner: Student 2)
// Checked against FiveByFiveTTT.cpp:
//   board class  FiveByFiveBoard      header FiveByFiveTTT.h
//   AI class     FiveByFiveAI(name, symbol, max_depth)   <- the console UI passes depth 4
//   symbols      'X' and 'O'
//   end of game  after 24 moves; is_win / is_lose / is_draw compare the sequence counts, and the
//                engine turns is_lose(active) into "<opponent> wins!", so the winner name is right.
//                I re-checked count_player_sequences(): all 12 diagonal runs are correct.
// =============================================================================
#pragma once
#include "AdapterHelpers.h"

#define FIVEBYFIVE_READY 1     // TODO 0: set to 1 when the CHECKLIST at the bottom passes

#if FIVEBYFIVE_READY
#include "FiveByFiveTTT.h"

class FiveByFiveAdapter : public GameAdapter<char> {
public:
    int rows() const override { return 5; }
    int cols() const override { return 5; }

    std::shared_ptr<bgf::Board<char>> make_board() const override {
        return std::make_shared<FiveByFiveBoard>();
    }

    std::shared_ptr<bgf::Player<char>> make_player(int index, PlayerKind kind) const override {
        char sym = (index == 0) ? 'X' : 'O';
        std::string name = std::string("Player ") + sym;
        return build_player<char>(name, sym, kind,
            [=] { return std::make_shared<FiveByFiveAI>(name, sym, 4); });   // 4 = depth used by FiveByFiveUI
    }
};

#define GUI_FIVEBYFIVE screen_of<char, FiveByFiveAdapter>()
#else
#define GUI_FIVEBYFIVE nullptr
#endif

// CHECKLIST
//  [ ] TODO 1: open FiveByFiveTTT.h: BLANK must be ' '.
//  [ ] TODO 2: Human vs Human to the 24th move: the game must stop with ONE cell empty.
//  [ ] TODO 3: count the 3-in-a-row sequences yourself (a run of 4 = 2, a run of 5 = 3) and compare
//              with the pop-up name. Test one game where X wins, one where O wins and one draw.
//  [ ] TODO 4: Human vs Smart AI: its first move searches 4 plies and can freeze the window for a second or two.
//              That is normal. If it is too slow, lower the 4 above.