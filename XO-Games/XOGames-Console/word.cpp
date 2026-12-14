#include "word.h"
#include <algorithm>
#include <iostream>
#include <limits>
#include <fstream>
#include <string>


using namespace bgf;
using namespace std;

// ===========Board========

void WordBoard::readFile()
{
	ifstream file("dic.txt");
	if (!file.is_open()) {
		cout << "File couldn't be opened.";
		return;
	}
	string line;
	while (getline(file, line)) {
		dictionary.insert(line);
	}
}

WordBoard::WordBoard():Board<char>(3, 3, BLANK){
	readFile();
}

bool WordBoard::isValidWord(string sequence) const {
	return dictionary.find(sequence) != dictionary.end();
}

bool WordBoard::update_board(const Move<char>& move) {
	int x = move.get_x();
	int y = move.get_y();
	char symbol = move.get_symbol();
	//handle all letters

	if (!in_bounds(x, y) || board[x][y] != BLANK) return false;

	board[x][y] = symbol;
	n_moves++;
	return true;
}
bool WordBoard::undo_move(const Move<char>& move) {
	int x = move.get_x();
	int y = move.get_y();

	if (!in_bounds(x, y) || board[x][y] == BLANK) {
		return false;
	}

	board[x][y] = BLANK;
	--n_moves;
	return true;
}
bool WordBoard::is_win(const Player<char>& player) const {
	string seq;
	//check horizontal
	for (int i = 0; i < 3; i++) {
		for (int j = 0; j < 3; j++)
		{
			seq += board[i][j];
		}
		if (isValidWord(seq)) return true;
		seq.clear();
	}
	seq.clear();
	//check vertical
	for (int j = 0; j < 3; j++) {
		for (int i = 0; i < 3; i++) {
			seq += board[i][j];
		}
		if (isValidWord(seq)) return true;
		seq.clear();
	}
	seq.clear();
	//check diagonals
	for (int i = 0; i < 3;i++) {
		seq += board[i][i];
	}
	if (isValidWord(seq)) return true;
	seq.clear();
	//check anti diagonal
	for (int i = 0; i < 3; i++) {
		seq += board[i][2 - i];
	}
	if (isValidWord(seq)) return true;
	
	return false;
}

bool WordBoard::is_draw(const bgf::Player<char>& player) const {
	return n_moves == 9 && !is_win(player);
}

//========== ConsoleUI ============

WordUI::WordUI() : ConsoleUI<char>(3){}

array<shared_ptr<Player<char>>, 2> WordUI::setup_players() {
	auto create_player = [this](const string& label, char symbol) ->shared_ptr<Player<char>> {
		string name = prompt_player_name(label);
		PlayerType type = prompt_player_type(label);

		switch (type) {
		case PlayerType::RANDOM:
			return make_shared<RandomPlayer<char>>(name, symbol);
		case PlayerType::AI:
			cout << "No Smart AI player option yet, defaulting to human..";
		case PlayerType::HUMAN:
		default:
			return make_shared<Player<char>>(name, symbol,PlayerType::HUMAN);
		}
		};


	return {
		create_player("Player 1", '1'),
		create_player("Player 2", '2')
	};
}

optional<Move<char>> WordUI::get_human_move(const Player<char>& player)
{
	int x, y;
	char letter;
	cout << "\n" << player.get_name() << "'s turn\n------------------\n"
		<< "Enter x and y (0 and 2) and a letter\n";

	while (!(cin >> x >> y >> letter)) {

	}
}
