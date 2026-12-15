#pragma once
#include "BoardGame_Framework.h"
#include <array>
#include <optional>
#include <string>
#include <vector>
#include <memory>
#include <utility>

class FourxFourTTTBoard : public bgf::Board<char> {
private:
	static constexpr char BLANK = ' ';
	static constexpr int MAX_MOVES = 20;
public:
	FourxFourTTTBoard();

	bool update_board(const bgf::Move<char>& move) override;
	bool is_win(const bgf::Player<char>& player) const override;
	bool is_draw(const bgf::Player<char>& player) const override;
	std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;
	bool undo_move(const bgf::Move<char>& move) override;
	std::unique_ptr<bgf::Board<char>> clone() const override;
};

//--------------------- FourxFourTTTMinimaxPlayer ---------------------

class FourxFourTTTMinimaxPlayer : public bgf::Player<char> {
private:
	int MAX_DEPTH = 4;
	char opponent_symbol() const;
	int minimax(bgf::Board<char>& sim_board, int depth, bool is_maximizing, int alpha, int beta) const;

public:
	FourxFourTTTMinimaxPlayer(std::string name, char symbol);
	int evaluate_board(const bgf::Board<char>& board) const;
	std::optional<bgf::Move<char>> choose_move() override;
};

//-----------UI-----------------

class FourxFourTTTUI : public bgf::ConsoleUI<char> {
public:
	FourxFourTTTUI();
	std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;
	std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override;
};