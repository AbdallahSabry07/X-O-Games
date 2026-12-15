#include "word.h"
#include <algorithm>
#include <iostream>
#include <limits>
#include <fstream>
#include <string>
#include <cctype>
#include <random>


using namespace bgf;
using namespace std;

// ===========Board========

void WordBoard::readFile()
{
	ifstream file("dic.txt"); //read the  file
	if (!file.is_open()) { 
		cout << "File couldn't be opened.";
		return;
	}
	string line; //a container
	while (getline(file, line)) {
		dictionary.insert(line); //insert/store it in dictionary variable
	}
}

//initializes the 3x3 board with blank cells, and reads the file once
WordBoard::WordBoard():Board<char>(3, 3, BLANK){ 
	readFile();
}

bool WordBoard::isValidWord(const string& sequence) const { 
	return dictionary.find(sequence) != dictionary.end(); //check if the sequence is valid (exists in dic)
}

bool WordBoard::update_board(const Move<char>& move) {
	int x = move.get_x();
	int y = move.get_y();
	char symbol = move.get_symbol();

	if (!in_bounds(x, y) || board[x][y] != BLANK 
		|| !isalpha(static_cast<unsigned char>(symbol))) return false;

	board[x][y] = toupper(static_cast<unsigned char>(symbol));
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

//checks every possible sequence in the board and if its valid
bool WordBoard::is_win(const Player<char>& player) const {
	string seq;

	//check horizontal
	for (int i = 0; i < 3; i++) {
		for (int j = 0; j < 3; j++)
		{
			if(board[i][j] != BLANK) seq += board[i][j];
		}
		if (isValidWord(seq)) return true;
		seq.clear();
	}
	seq.clear();
	//check vertical
	for (int j = 0; j < 3; j++) {
		for (int i = 0; i < 3; i++) {
			if (board[i][j] != BLANK) seq += board[i][j];
		}
		if (isValidWord(seq)) return true;
		seq.clear();
	}
	seq.clear();
	//check diagonals
	for (int i = 0; i < 3;i++) {
		if (board[i][i] != BLANK) seq += board[i][i];
	}
	if (isValidWord(seq)) return true;
	seq.clear();
	//check anti diagonal
	for (int i = 0; i < 3; i++) {
		if (board[i][2-i] != BLANK) seq += board[i][2 - i];
	}
	if (isValidWord(seq)) return true;
	
	return false;
}

bool WordBoard::is_draw(const bgf::Player<char>& player) const {
	return n_moves == 9 && !is_win(player);
}

unique_ptr<Board<char>> WordBoard::clone() const {
	return make_unique<WordBoard>(*this);
}

vector<Move<char>> WordBoard::get_valid_moves(char letter) const {
	vector<Move<char>> moves;
	moves.reserve(9 - n_moves);
	random_device rd;		//create a random device(provides a source of random values)
	mt19937 gen(rd());			// creates the actual number generator
	uniform_int_distribution<>dist(0, 25);	 //creates the distribution between the alphabet letters

	for (int i = 0; i < rows; ++i) {
		for (int j = 0; j < columns; ++j) {
			if (board[i][j] == BLANK) {
				char randomLetter = 'A' + dist(gen);		 // asks the dist to generate a random integer using gen
				moves.emplace_back(i, j, randomLetter);
			}
		}
	}
	return moves;
}
// ========= Word TTT Smart AI ========

// Scores a position by looking ahead, assuming both sides play their best.
// Called AFTER a move was played that did not form a word.
//   depth      : how many moves ahead we already are (the root move was depth 0)
//   maximizing : true  -> it's MY turn (I want the highest score)
//                false -> it's the OPPONENT's turn (they want the lowest score)
// Scores: +10 - depth = I form a word, depth - 10 = the opponent forms a word, 0 = nothing yet
int WordAI::search(WordBoard& b, int depth, bool maximizing) const
{
	// Base case: reached the depth limit or the board is full -> no result, score 0
	if (depth == max_depth || b.get_n_moves() >= 9) return 0;

	// Start from the worst possible value for whoever is choosing,
	// so the first real score always replaces it
	int best = maximizing ? -1000 : 1000;

	for (int i = 0; i < 3; i++) {                       // every row
		for (int j = 0; j < 3; j++) {                   // every column
			if (b.get_cell(i, j) != ' ') continue;      // skip occupied cells

			for (char letter = 'A'; letter <= 'Z'; letter++) {   // try all 26 letters
				Move<char> move(i, j, letter);
				b.update_board(move);                   // play the candidate move

				int score;
				if (b.is_win(*this)) {
					// A word now exists, so whoever just moved formed it.
					// Winning sooner is better, hence the depth in the formula.
					score = maximizing ? (10 - depth) : (depth - 10);
				}
				else {
					// No word yet: let the other side reply (turn flips with !maximizing)
					score = search(b, depth + 1, !maximizing);
				}

				b.undo_move(move);                      // restore the board for the next candidate

				// I keep the highest score, the opponent keeps the lowest
				best = maximizing ? max(best, score) : min(best, score);
			}
		}
	}
	return best;
}

WordAI::WordAI(string name, char symbol, int max_depth)
	: Player<char>(name, symbol, PlayerType::AI), max_depth(max_depth) {}

optional<Move<char>> WordAI::choose_move() {
	const Board<char>* real = get_board_ptr();
	if (!real) return nullopt;

	unique_ptr<Board<char>> copy = real->clone();
	WordBoard* sim = dynamic_cast<WordBoard*>(copy.get());
	if (!sim) return nullopt;

	int best_score = -1000;
	vector<Move<char>> best_moves;

	for (int i = 0; i < 3; i++) {
		for (int j = 0; j < 3; j++) {
			if (sim->get_cell(i, j) != ' ') continue;      // skip occupied cells

			for (char letter = 'A'; letter <= 'Z'; letter++) {
				Move<char> move(i, j, letter);
				sim->update_board(move);

				int score;
				if (sim->is_win(*this)) score = 10;        // this move forms a word
				else score = search(*sim, 1, false);       // otherwise, see the opponent's reply

				sim->undo_move(move);

				if (score > best_score) {                  // strictly better: start a new list
					best_score = score;
					best_moves.clear();
					best_moves.push_back(move);
				}
				else if (score == best_score) {            // tie: keep it as a candidate
					best_moves.push_back(move);
				}
			}
		}
	}

	if (best_moves.empty()) return nullopt;
	uniform_int_distribution<int> dist(0, static_cast<int>(best_moves.size()) - 1);
	return best_moves[dist(rng)];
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
			return make_shared<WordAI>(name, symbol);
		case PlayerType::HUMAN:
		default:
			return make_shared<Player<char>>(name, symbol,PlayerType::HUMAN);
		}
		};


	return {
		create_player("Player 1", 'A'),
		create_player("Player 2", 'B')
	};
}

optional<Move<char>> WordUI::get_human_move(const Player<char>& player)
{
	int x, y;
	char letter;
	cout << "\n" << player.get_name() << "'s turn\n------------------\n"
		<< "Enter row and column (0 to 2), and a letter\n";

	while (!(cin >> x >> y >> letter) || x < 0 || x > 2 || y < 0 || y > 2 
		|| !isalpha(static_cast<unsigned char>(letter))) {
		cin.clear();
		cin.ignore(numeric_limits<streamsize>::max(), '\n');
		cout << "Invalid input. Please enter two numbers between 0 and 2, and a valid letter: ";
	}
	letter = toupper(static_cast<unsigned char>(letter));
	
	return Move<char>(x,y,letter);
}
