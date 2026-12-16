#pragma once
#include "BoardGame_Framework.h"
#include "MoveHistory.h"

#include <optional>
#include <utility>
#include <vector>

class InfinityBoard : public bgf::Board<char> {
public:
    static constexpr char BLANK = ' ';
    static constexpr int  MAX_MARKS = 6;

    InfinityBoard();

    bool update_board(const bgf::Move<char>& move) override;
    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;

    std::optional<std::pair<int, int>> next_to_vanish() const;

    bool is_win(const bgf::Player<char>& player) const override;
    bool is_draw(const bgf::Player<char>& player) const override;

private:
    MoveHistory history;

    bool has_line(char symbol) const;
};