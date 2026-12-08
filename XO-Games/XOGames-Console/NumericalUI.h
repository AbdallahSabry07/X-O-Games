#pragma once
#include "BoardGame_Framework.h" 
#include <optional>
#include <string>
#include <vector>
#include <array>
#include <memory>


//UI class for the Numerical Tic-Tac-Toe game, derived from ConsoleUI<int>
class NumericalUI : public bgf::ConsoleUI<int> 
{
private:

	// a helper function to get the available numbers for a player based on their symbol(odd,even) and the current board state
	std::vector<int> getAvailableNumbers(const bgf::Player<int>& player);
	
	// a helper function to validate the input number for a player based on the available numbers
	bool isValidNumber(int number, const bgf::Player<int>& player);
	
public:
	// a constant representing a blank cell on the board
	static constexpr int BLANK = 0;

	 // a default constructor that initializes the cell width to 3
	NumericalUI();

	// inherited methods from ConsoleUI<int> that are overridden to provide specific functionality
	std::array<std::shared_ptr<bgf::Player<int>>, 2>setup_players() override;
	std::optional<bgf::Move<int>> get_human_move(const bgf::Player<int>& player) override;

	// inherited method from ConsoleUI<int> that is overridden to display the board matrix in a specific format
	void display_board_matrix(const std::vector<std::vector<int>>& matrix) const override; 

};

