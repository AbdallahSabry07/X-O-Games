#include "FiveByFiveTTT.h"
#include <algorithm>
#include <iostream>
#include <limits>
using namespace bgf;
using namespace std;

//================== FiveByFiveTTTBoard ====================


int FiveByFiveBoard::count_player_sequences(char symbol) const {
    int count = 0;

    //check rows
    for (int i = 0; i < 5; i++) {
        int seq_length = 0;

        for (int j = 0; j < 5; j++) {
			if (board[i][j] == symbol) { // increment sequence length if the current cell matches the symbol
                ++seq_length;

				if (seq_length >= 3) { //increment count if the sequence length is 3 or more(length 3 -> 1 sequence, length 4 -> 2 sequences, length 5 -> 3 sequences)
                    ++count;
                }
            }
            else {
				seq_length = 0; //reset sequence length if the current cell does not match the symbol
            }
        }
    }

    // check columns
    for (int j = 0; j < 5; j++) {
        int seq_length = 0;

        for (int i = 0; i < 5; i++) {
            if (board[i][j] == symbol) {
                ++seq_length;

                if (seq_length >= 3) {
                    ++count;
                }
            }
            else {
                seq_length = 0;
            }
        }
    }

    // check left diagonals
    // main diagonal
    int seq_length = 0;
    for (int i = 0; i < 5; i++) {
        if (board[i][i] == symbol) {
            ++seq_length;

            if (seq_length >= 3) {
                ++count;
            }
        }
        else {
            seq_length = 0;
        }
    }

    // diagonals one cell away
    int seq_length2 = 0;
    for (int i = 1; i < 5; i++) {
        if (board[i][i - 1] == symbol) {
            ++seq_length2;

            if (seq_length2 >= 3) {
                ++count;
            }
        }
        else {
            seq_length2 = 0;
        }
    }

    int seq_length3 = 0;

    for (int i = 1; i < 5; i++) {
        if (board[i - 1][i] == symbol) {
            ++seq_length3;

            if (seq_length3 >= 3) {
                ++count;
            }
        }
        else {
            seq_length3 = 0;
        }
    }

    // diagonals two cells away
    int seq_length4 = 0;

    for (int i = 2; i < 5; i++) {
        if (board[i][i - 2] == symbol) {
            ++seq_length4;

            if (seq_length4 >= 3) {
                ++count;
            }
        }
        else {
            seq_length4 = 0;
        }
    }

    int seq_length5 = 0;

    for (int i = 2; i < 5; i++) {
        if (board[i - 2][i] == symbol) {
            ++seq_length5;

            if (seq_length5 >= 3) {
                ++count;
            }
        }
        else {
            seq_length5 = 0;
        }
    }

    // check right diagonals
    //main right diagonal
    int seq_length6 = 0;

    for (int i = 0; i < 5; i++) {
        if (board[i][4 - i] == symbol) {
            ++seq_length6;

            if (seq_length6 >= 3) {
                ++count;
            }
        }
        else {
            seq_length6 = 0;
        }
    }

    // right diagonals one cell away
    int seq_length7 = 0;

    for (int i = 0; i < 4; i++) {
        if (board[i][3 - i] == symbol) {
            ++seq_length7;

            if (seq_length7 >= 3) {
                ++count;
            }
        }
        else {
            seq_length7 = 0;
        }
    }

    int seq_length8 = 0;

    for (int i = 1; i < 5; i++) {
        if (board[i][5 - i] == symbol) {
            ++seq_length8;

            if (seq_length8 >= 3) {
                ++count;
            }
        }
        else {
            seq_length8 = 0;
        }
    }

    // right diagonals two cells away
    int seq_length9 = 0;
    for (int i = 0; i < 3; i++) {
        if (board[i][2 - i] == symbol) {
            ++seq_length9;

            if (seq_length9 >= 3) {
                ++count;
            }
        }
        else {
            seq_length9 = 0;
        }
    }

    int seq_length10 = 0;

    for (int i = 2; i < 5; i++) {
        if (board[i][6 - i] == symbol) {
            ++seq_length10;

            if (seq_length10 >= 3) {
                ++count;
            }
        }
        else {
            seq_length10 = 0;
        }
    }

    return count;
}


FiveByFiveBoard::FiveByFiveBoard() :Board<char>(5, 5, BLANK) {} //inistantiate a 5x5 board with blank spaces

bool FiveByFiveBoard::update_board(const Move<char>& move) {
	int x = move.get_x();
	int y = move.get_y();
	char sym = move.get_symbol();
	if (!in_bounds(x, y) || board[x][y] != BLANK || n_moves >= MAX_MOVES) {
		return false;
	}
	board[x][y] = sym;
	++n_moves;
	return true;
}

bool FiveByFiveBoard::undo_move(const Move<char>& move) { 
	int x = move.get_x();
	int y = move.get_y();
	if (!in_bounds(x, y) || board[x][y] == BLANK) {
		return false;
	}
	board[x][y] = BLANK;
	--n_moves;
	return true;
}

bool FiveByFiveBoard::is_win(const Player<char>& player) const {
	char symbol = player.get_symbol();
	char opponent_symbol = (symbol == 'X') ? 'O' : 'X';
	
	if (n_moves >= MAX_MOVES && (count_player_sequences(symbol) > count_player_sequences(opponent_symbol))) {
		return true;
	}
	return false;
}
bool FiveByFiveBoard::is_lose(const Player<char>& player) const {
	char symbol = player.get_symbol();
	char opponent_symbol = (symbol == 'X') ? 'O' : 'X';

	if (n_moves >= MAX_MOVES && count_player_sequences(opponent_symbol) > count_player_sequences(symbol)) {
		return true;
	}
	return false;
}
bool FiveByFiveBoard::is_draw(const Player<char>& player) const {
	if (!is_win(player) && !is_lose(player) && n_moves >= MAX_MOVES) {
		return true;
	}
	return false;
}

unique_ptr<Board<char>> FiveByFiveBoard::clone() const
{
	return std::make_unique<FiveByFiveBoard>(*this);
}

vector<Move<char>> FiveByFiveBoard::get_valid_moves(char symbol) const
{
	vector<Move<char>> valid_moves;
	for (int i = 0; i < 5; i++) {
		for (int j = 0; j < 5; j++) {
			if (board[i][j] == BLANK) {
				valid_moves.push_back(Move<char>(i, j, symbol));
			}
		}
	}
	return valid_moves;
}

// ========== Smart AI ==========

FiveByFiveAI::FiveByFiveAI(string name, char symbol, int max_depth)
    : Player<char>(name, symbol, PlayerType::AI), max_depth(max_depth) {}

char FiveByFiveAI::opponent_symbol() const {
    return (symbol == 'X') ? 'O' : 'X';
}

// Scores a board from this AI's point of view:
// positive = I'm ahead, negative = the opponent is ahead.
int FiveByFiveAI::evaluate(const FiveByFiveBoard& b) const {
    // Completed sequences are what actually win the game, so they count the most:
    // (my sequences - opponent's sequences) * 10
    int score = 10 * (b.count_player_sequences(symbol)
        - b.count_player_sequences(opponent_symbol()));

    // The 4 directions a line of 3 can go, as (row step, column step) pairs:
    // right, down, down-right, down-left. (The reverse directions cover the same cells.)
    const int dx[4] = { 0, 1, 1, 1 };
    const int dy[4] = { 1, 0, 1, -1 };

    // Look at every possible "window" of 3 cells in a line:
    for (int i = 0; i < 5; i++){                  // window start row
        for (int j = 0; j < 5; j++)  {                   // window start column
            for (int d = 0; d < 4; d++) {               // window direction

                // Skip windows whose 3rd cell would fall outside the board
                if (!b.in_bounds(i + 2 * dx[d], j + 2 * dy[d])) continue;

                // Count how many cells of this window belong to each player
                int mine = 0, theirs = 0;
                for (int k = 0; k < 3; k++) {
                    char c = b.get_cell(i + k * dx[d], j + k * dy[d]);
                    if (c == symbol) mine++;
                    else if (c == opponent_symbol()) theirs++;
                    // anything else is an empty cell, so we ignore it
                }

                // Two of mine and none of theirs: one more mark completes a sequence (+3)
                if (theirs == 0 && mine == 2) score += 3;
                // The same threat from the opponent (-3). Playing in the empty cell
                // removes this penalty, which is what makes the AI block.
                if (mine == 0 && theirs == 2) score -= 3;
            }
        }
    }
    return score;
}

int FiveByFiveAI::search(FiveByFiveBoard& b, int depth, int alpha, int beta, bool maximizing) const {
    // stop if the game is over (24 moves played) or we reached the depth limit
    if (b.get_n_moves() >= 24 || depth == max_depth) return evaluate(b);

    if (maximizing) {                                   // my turn: pick the highest score
        int best = -1000000;
        for (const auto& move : b.get_valid_moves(symbol)) {
            b.update_board(move);                       // try the move
            best = max(best, search(b, depth + 1, alpha, beta, false));
            b.undo_move(move);                          // take it back
            alpha = max(alpha, best);                   // update my guaranteed score
            if (beta <= alpha) break;                   // prune
        }
        return best;
    }
    else {                                              // opponent's turn: pick the lowest score
        int best = 1000000;
        for (const auto& move : b.get_valid_moves(opponent_symbol())) {
            b.update_board(move);
            best = min(best, search(b, depth + 1, alpha, beta, true));
            b.undo_move(move);
            beta = min(beta, best);                     // update the opponent's guaranteed score
            if (beta <= alpha) break;                   // prune
        }
        return best;
    }
}

optional<Move<char>> FiveByFiveAI::choose_move() {
    const Board<char>* real = get_board_ptr(); //store the pointer that the engine gave
    if (!real) return nullopt;

    unique_ptr<Board<char>> copy = real->clone(); //makes a copy of the board to experiment on
    FiveByFiveBoard* sim = dynamic_cast<FiveByFiveBoard*>(copy.get()); // converts the pointer back to the board's parameter type
    if (!sim) return nullopt;

    //used to skip the tree when its pointless to continue
    int alpha = -1000000; //the best score im guaranteed
    int beta = 1000000; //the best lowest score the opponent is guaranteed to give me
    int best_score = -1000000;
    optional<Move<char>> best_move = nullopt;

    for (const auto& move : sim->get_valid_moves(symbol)) {
        sim->update_board(move);
        int score = search(*sim, 1, alpha, beta, false);
        sim->undo_move(move);

        if (score > best_score) {
            best_score = score;
            best_move = move;
        }
        alpha = max(alpha, best_score);
    }
    return best_move;
}

//============= FiveByFiveConsoleUI ====================

FiveByFiveUI::FiveByFiveUI() : ConsoleUI<char>(3) {}

array<shared_ptr<Player<char>>, 2> FiveByFiveUI::setup_players()
{
    auto create_player = [this](const string& label, char symbol) ->shared_ptr<Player<char>> {
        string name = prompt_player_name(label);
        PlayerType type = prompt_player_type(label);

        switch (type) {
        case PlayerType::RANDOM:
            return make_shared<RandomPlayer<char>>(name, symbol);
        case PlayerType::AI:
            return make_shared<FiveByFiveAI>(name, symbol,4);
        case PlayerType::HUMAN:
        default:
            return make_shared<Player<char>>(name, symbol,PlayerType::HUMAN);
        }
    };

    return {
        create_player("Player X", 'X'),
        create_player("Player O", 'O')
    };
}

optional<Move<char>> FiveByFiveUI::get_human_move(const Player<char>& player)
{
    int x, y;
    cout << "\n" << player.get_name() << " (" << player.get_symbol()
        << "), enter x and y (0 to 4): ";

    while (!(cin >> x >> y) || x < 0 || x > 4 || y < 0 || y > 4) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Invalid input. Please enter two numbers between 0 and 4: ";
    }

    return Move<char>(x, y, player.get_symbol());
}


