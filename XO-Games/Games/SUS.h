#pragma once

#include <array>
#include <memory>
#include <optional>
#include <string>
#include <cctype>
#include <string>
#include <vector>
#include <iostream>
#include <iomanip>
#include "BoardGame_Framework.h"


class SUSboard : public bgf::Board<char>
{
private:
    static constexpr char BLANK = ' ';
    bool check_table[8] = {0};
    int win_points[2] = {0, 0};
    void calculate_points();
    void update_win_points(int number_player);
    
public:
    SUSboard();
    
    int player_index(const bgf::Player<char>& player) const;
    bool update_board(const bgf::Move<char>& move) override;
    bool Is_taken() const;
    bool is_win(const bgf::Player<char>& player) const override;
    bool is_lose(const bgf::Player<char>& player) const override;
    bool is_draw(const bgf::Player<char>& player) const override;
    bool undo_move(const bgf::Move<char>& move) override;

    std::unique_ptr<bgf::Board<char>> clone() const override;
    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;
};


class SUSPlayerAI : public bgf::Player<char>
{
private:
    char opponent_symbol() const;
    int minimax(bgf::Board<char>& sim_board, int depth, bool is_maximizing) const;
public:
    SUSPlayerAI(std::string name, char order);
    std::optional<bgf::Move<char>> choose_move() override;
};

class SUSConsole : public bgf::ConsoleUI<char>
{
public:
    SUSConsole();
    
    std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;
    std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override;
};

