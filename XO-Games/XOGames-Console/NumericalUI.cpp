#include "NumericalUI.h"
#include <iostream>
#include <iomanip>
#include <string>
#include <vector>
using namespace std;
using namespace bgf;



vector<int> NumericalUI::getAvailableNumbers(const Player<int>& player)
{
	vector<int> numbers;
	const Board<int>* board = player.get_board_ptr();
	if (!board) return {};

	const vector<vector<int>>& board_matrix = board->get_board_matrix();
	if (player.get_symbol() == 'O')
	{
		for (int k = 1; k <= 9; k+=2)
		{
			bool found = false;
			for (unsigned int i = 0; i < board_matrix.size(); ++i)
			{
				for (unsigned int j = 0; j < board_matrix[i].size(); ++j)
				{
					if (board_matrix[i][j] == k)
					{
						found = true;
					}
				}
			}
			if (found == false) numbers.push_back(k);	
		}
	}
	else
	{
		for (int k = 2; k <= 8; k += 2)
		{
			bool found = false;
			for (unsigned int i = 0; i < board_matrix.size(); ++i)
			{
				for (unsigned int j = 0; j < board_matrix[i].size(); ++j)
				{
					if (board_matrix[i][j] == k)
					{
						found = true;
					}
				}
			}
			if (found == false) numbers.push_back(k);
		}
	}
	return numbers;
}

bool NumericalUI::isValidNumber(int number, const Player<int>& player)
{
	vector<int> availableNumbers = getAvailableNumbers(player);
	for (int n : availableNumbers)
	{
		if (n == number)
		{
			return true;
		}
	}
	return false;
}

NumericalUI::NumericalUI() : ConsoleUI<int>(3){}

array<shared_ptr<Player<int>>, 2>NumericalUI::setup_players() {
	auto create_player = [this](const string& label, int symbol) -> shared_ptr<Player<int>> {

		string name = prompt_player_name(label);
		PlayerType playerType = prompt_player_type(label);

		switch (playerType) {
		case PlayerType::HUMAN:
		default:
			return make_shared<Player<int>>(name, symbol, playerType);

		case PlayerType::RANDOM:
			return make_shared<RandomPlayer<int>>(name, symbol);

			//TODO (bonus): case PlayerType::AI:
			//	return make_shared<>

		}
		};

	return {
		create_player("Player 1 (ODD)", 'O'),
		create_player("Player 2 (EVEN)", 'E')
	};
}

optional<Move<int>> NumericalUI:: get_human_move(const Player<int>& player) {
	int row;
	int col;
	int chosenNum;
	vector<int> availableNumbers = getAvailableNumbers(player);

	cout << player.get_name() << "'s turn\n"
		<< "Choose a cell by row and column (each between 0 and 2), and a number from the available options:\n";
	cout << "Available numbers: ";
	for (unsigned int i = 0; i < availableNumbers.size(); i++)
	{
		cout << availableNumbers[i] << " ";
	}
	cout << "\nEnter row, column, number: ";

	while (!(cin >> row >> col >> chosenNum) || row < 0 || row > 2
		|| col < 0 || col > 2 || !isValidNumber(chosenNum, player)) {
		cin.clear();
		cin.ignore(numeric_limits<streamsize>::max(), '\n');
		cout << "Invalid input, please enter two numbers between 0 and 2, and a number from the available options:\n ";
		cout << "Available numbers: ";
		for (unsigned int i = 0; i < availableNumbers.size(); i++)
		{
			cout << availableNumbers[i] << " ";
		}
		cout << "\nEnter row, column, number: ";
	}

	return Move<int>(row, col, chosenNum);
}

void NumericalUI::display_board_matrix(const vector<vector<int>>& matrix) const
{
	if (matrix.empty() || matrix[0].empty()) return;

	int rows = static_cast<int>(matrix.size());
	int cols = static_cast<int>(matrix[0].size());

	cout << "\n    ";
	for (int j = 0; j < cols; ++j)
		cout << setw(cell_width + 1) << j;
	cout << "\n   " << string((cell_width + 2) * cols, '-') << "\n";

	for (int i = 0; i < rows; ++i) {
		cout << setw(2) << i << " |";
		for (int j = 0; j < cols; ++j) {

			cout << setw(cell_width);
			if (matrix[i][j] == BLANK) {
				cout << ' ' << " |";
			}
			else {
				cout << matrix[i][j] << " |";
			}
			
		}
		cout << "\n   " << string((cell_width + 2) * cols, '-') << "\n";

	}
	
	cout << endl;
}
