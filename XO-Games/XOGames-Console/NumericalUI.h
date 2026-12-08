#pragma once
#include "BoardGame_Framework.h" 
#include <optional>
#include <string>
#include <vector>
#include <array>
#include <memory>

class NumericalUI : public ConsoleUI<int> 
{
public:
	static constexpr int BLANK = 0;
	std::vector<int> getAvailableNumbers(const bgf::Player<int>& player);
	bool isValidNumber(int number, const bgf::Player<int>& player);

	NumericalUI();

	std::array<std::shared_ptr<bgf::Player<int>>, 2>setup_players() override;
	std::optional<Move<int>> get_human_move(const bgf::Player<int>& player) override;

	void display_board_matrix(const std::vector<std::vector<int>>& matrix) const override; 

};

