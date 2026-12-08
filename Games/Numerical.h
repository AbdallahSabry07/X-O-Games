
#pragma once
 
#include "lib\BoardGame_Framework.h"
#include <array>
#include <memory>
#include <optional>
#include <string>
#include <vector>

class NumericalBoard : public bgf::Board<int> {
private:
    static const int BLANK = 0;

public:
    NumericalBoard();

    bool used_num(int number) const;

    bool update_board(const bgf::Move<int>& move) override;
    bool undo_move(const bgf::Move<int>& move) override;
    bool is_win(const bgf::Player<int>& player) const override;
    bool is_draw(const bgf::Player<int>& player) const override;

    std::unique_ptr<bgf::Board<int>> clone() const override;
    std::vector<bgf::Move<int>> get_valid_moves(int num) const override;
};

class NumericalPlayer : public bgf::Player<int> {
private:
    static const int MAX_DEPTH = 3;
    int opponent_nums() const;
    int minimax(bgf::Board<int>& sim_board, int depth, bool is_maximizing) const;

public:
    NumericalPlayer(std::string name, int num);

    std::optional<bgf::Move<int>> choose_move() override;
};

class NumericalConsoleUI : public bgf::ConsoleUI<int> {
public:
    NumericalConsoleUI();

    std::array<std::shared_ptr<bgf::Player<int>>, 2> setup_players() override;
    std::optional<bgf::Move<int>> get_human_move(const bgf::Player<int>& player) override;
};