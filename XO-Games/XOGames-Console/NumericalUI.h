#pragma once
#include "BoardGame_Framework.h" 
#include <optional>
#include <string>
#include <vector>
using namespace std;
using namespace bgf;

class NumericalUI : public ConsoleUI<int> 
{
public:
	vector<int> getAvailableNumbers(const Player<int>& player);
	bool isValidNumber(int number, const Player<int>& player);

	NumericalUI();

	array<shared_ptr<Player<int>>, 2>setup_players() override;
	optional<Move<int>> get_human_move(const Player<int>& player) override;

	void display_board_matrix(const vector<vector<int>>& matrix) const override; 

};

