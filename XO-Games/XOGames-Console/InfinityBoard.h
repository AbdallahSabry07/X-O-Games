#pragma once

#include <array>
#include <memory>
#include <optional>
#include <string>
#include <cctype>
#include <string>
#include <vector>
#include <deque>
#include <iostream>
#include <iomanip>
#include "InfinityUI.h"
#include "BoardGame_Framework.h"

class InfinityBoard : public bgf::Board<char> {
private:

    struct MoveRecord {
    int player;
    int x, y;
    bool removed;
    int old_x, old_y;
    };

    std::deque<std::pair<int,int>> timer[2];
    std::vector<MoveRecord> history;
    static constexpr char BLANK = ' ';
    static constexpr int MAX_MARKS = 3; 
    int num_step = 0;

public:
    InfinityBoard();
    bool update_board(const bgf::Move<char>& move) override;
    bool undo_move(const bgf::Move<char>& move) override;
    bool is_win(const bgf::Player<char>& player) const override;
    bool is_draw(const bgf::Player<char>& player) const override;
    std::unique_ptr<bgf::Board<char>> clone() const override;
    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;
};