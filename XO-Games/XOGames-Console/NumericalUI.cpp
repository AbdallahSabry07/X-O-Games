#include "NumericalUI.h"
#include <iostream>
#include <iomanip>
#include <string>
#include <vector>
using namespace std;
using namespace bgf;



vector<int> NumericalUI::getAvailableNumbers(const Player<int>& player)
{
	vector<int> numbers;		 // a vector to store the available numbers for the player
	const Board<int>* board = player.get_board_ptr();	 // get the board pointer from the player and store it in a const board variable
	if (!board) return {};		 // if no board exists return an empty vector

	const vector<vector<int>>& board_matrix = board->get_board_matrix();	// get the board matrix from the board and store it in a const reference vector variable
	// if the player's symbol is odd, 
	// check for odd numbers from 1 to 9, if the player is even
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
						found = true; //set to true if found on the board
					}
				}
			}
			if (found == false) numbers.push_back(k);	// if the number is not found on the board, add it to the available numbers vector
		}
	}
	// else if the player's symbol is even, check for even numbers from 2 to 8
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
	vector<int> availableNumbers = getAvailableNumbers(player); //a container to store the available numbers
	// check if the input number is in the available numbers vector, 
	// if it is return true, else return false
	for (int n : availableNumbers)
	{
		if (n == number)
		{
			return true;
		}
	}
	return false;
}

NumericalUI::NumericalUI() : ConsoleUI<int>(3){} // constructor, initializes the cell width to 3

array<shared_ptr<Player<int>>, 2>NumericalUI::setup_players() { // 2 players, one for odd and one for even numbers

	// a lambda function to create a player based on the label (player's name) and symbol(O or E)
	auto create_player = [this](const string& label, int symbol) -> shared_ptr<Player<int>> {

		string name = prompt_player_name(label);	//a container to store the player's name, prompts the user to enter a name for the player
		PlayerType playerType = prompt_player_type(label);	//a container to store the player's type, prompts the user to choose a player type

		// create a player object and return it based on the player's type
		switch (playerType) {
		case PlayerType::HUMAN:
		default:
			return make_shared<Player<int>>(name, symbol, playerType);

		case PlayerType::RANDOM:
			return make_shared<RandomPlayer<int>>(name, symbol);

		case PlayerType::AI:
			cout << "No AI player available yet. Defaulting to Human player.\n";
			return make_shared<Player<int>>(name, symbol, PlayerType::HUMAN);

		}
		};

	return {
		//creates the two players
		create_player("Player 1 (ODD)", '1'),
		create_player("Player 2 (EVEN)", '2')
	};
}


optional<Move<int>> NumericalUI::get_human_move(const Player<int>& player) { // gets the move and validates it, returns an optional move object
	int row;
	int col;
	int chosenNum;
	vector<int> availableNumbers = getAvailableNumbers(player);


	//prompts the player to enter a row, column, and number
	cout << player.get_name() << "'s turn\n------------------\n"
		<< "Choose a cell by row and column (each between 0 and 2), and a number from the available options:\n";
	cout << "Available numbers: ";
	for (unsigned int i = 0; i < availableNumbers.size(); i++)
	{
		cout << availableNumbers[i] << " ";
	}
	cout << "\nEnter row, column, number: ";

	// keeps prompting the player until a valid input is received with validation
	while (!(cin >> row >> col >> chosenNum) || row < 0 || row > 2
		|| col < 0 || col > 2 || !isValidNumber(chosenNum, player)) {

		cin.clear(); // clears the error state of the input to allow for new input

		cin.ignore(numeric_limits<streamsize>::max(), '\n');	//ignores the rest of the input line to prevent invalid input

		cout << "---------------------------------\n"
			<< "Invalid input. Please enter two numbers between 0 and 2 for row and column, and a number from the available options.\n";
		cout << "Available numbers: ";
		for (unsigned int i = 0; i < availableNumbers.size(); i++)
		{
			cout << availableNumbers[i] << " ";
		}
		cout << "\nEnter row, column, number: ";
	}

	//return the validated move object
	return Move<int>(row, col, chosenNum);
}

void NumericalUI::display_board_matrix(const vector<vector<int>>& matrix) const 
{
	if (matrix.empty() || matrix[0].empty()) return; // if the matrix is empty or the first row is empty, return

	int rows = static_cast<int>(matrix.size()); //stores the rows directly from the matrix size
	int cols = static_cast<int>(matrix[0].size());	//sotres the columns directly from the matrix size by accessing the first row 

	// taken from the framework directly, but modified to display a blank cell as a space instead of 0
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
