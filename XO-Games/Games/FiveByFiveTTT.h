#pragma once
#include "BoardGame_Framework.h"
#include <array>
#include <memory>
#include <optional>
#include <string>
#include <vector>

//========Board=======
class FiveByFiveBoard : public bgf::Board<char> {
private:
    static constexpr char BLANK = ' ';
	const int MAX_MOVES = 24;
	int playerXScore = 0;
	int playerOScore = 0;
public:
    FiveByFiveBoard();

	int count_player_sequences(char symbol) const; //a helper function to count sequences of 3 or more symbols for a player

    bool update_board(const bgf::Move<char>& move) override;
    bool undo_move(const bgf::Move<char>& move) override;
    bool is_win(const bgf::Player<char>& player) const override;
    bool is_draw(const bgf::Player<char>& player) const override;
	bool is_lose(const bgf::Player<char>& player) const override;

    std::unique_ptr<bgf::Board<char>> clone() const override;
    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;
};

// ========= Smart AI ==========
class FiveByFiveAI : public bgf::Player<char> {
private:
    int max_depth; // how many moves ahead to look
    char opponent_symbol() const;
    int evaluate(const FiveByFiveBoard& board) const;
    int search(FiveByFiveBoard& board, int depth, int alpha, int beta, bool maximizing) const;
public:
    FiveByFiveAI(std::string name, char symbol, int max_depth = 4);
    std::optional<bgf::Move<char>> choose_move() override;
};

//==========UI==========
class FiveByFiveUI : public bgf::ConsoleUI<char> {
public:
    FiveByFiveUI();

    std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;
    std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override;
};