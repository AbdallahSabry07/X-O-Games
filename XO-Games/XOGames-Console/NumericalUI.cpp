#include "NumericalUI.h"
#include <iostream>
using namespace std;
using namespace bgf;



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

	cout << player.get_name() << " (" << player.get_symbol()
		<< "), enter x and y (0 to 2), and your move: ";

	while (!(cin >> row >> col >> chosenNum) || row < 0 || row > 2
		|| col < 0 || col > 2 ) {
		cin.clear();
		cin.ignore(numeric_limits<streamsize>::max(), '\n');
		cout << "Invalid input, please enter two numbers between 0 and 2, and a number ";
	}

	return Move<int>(row, col, chosenNum);
}