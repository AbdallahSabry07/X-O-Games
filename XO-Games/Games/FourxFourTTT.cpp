#include "FourxFourTTT.h"
#include <iostream>
#include <cstdlib>
#include <limits>
#include <string>
#include <algorithm>

FourxFourTTTBoard::FourxFourTTTBoard() : bgf::Board<char>(4, 4, BLANK) {
	board[0][0] = 'O';
	board[0][1] = 'X';
	board[0][2] = 'O';
	board[0][3] = 'X';
	board[3][0] = 'X';
	board[3][1] = 'O';
	board[3][2] = 'X';
	board[3][3] = 'O';
}
bool FourxFourTTTBoard::update_board(const bgf::Move<char>& move) {
	int x = move.get_x();
	int y = move.get_y();
	char symbol = move.get_symbol();

	if (!move.has_origin()) { return false; }

	int origin_x = move.get_origin()->first;
	int origin_y = move.get_origin()->second;

	if (!in_bounds(x, y) || !in_bounds(origin_x, origin_y) || std::abs(origin_x - x) + std::abs(origin_y - y) != 1 ||
		board[origin_x][origin_y] != symbol || board[x][y] != BLANK ) {
		return false;
	}

	board[x][y] = symbol;
	board[origin_x][origin_y] = BLANK;
	++n_moves;
	return true;
}
bool FourxFourTTTBoard::is_win(const bgf::Player<char>& player) const {
	char symbol = player.get_symbol();
	const int directions[4][2] = { {0, 1}, {1, 0}, {1, 1}, {1, -1} }; // right, down, diagonal down-right, diagonal down-left

	for (int i = 0; i < rows; ++i) {
		for (int j = 0; j < columns; ++j) {
			if (board[i][j] == symbol) {
				for (const auto& dir : directions) {
					int count = 1;
					int x = i + dir[0];
					int y = j + dir[1];
					while (in_bounds(x, y) && board[x][y] == symbol) {
						++count;
						if (count == 3) return true;
						x += dir[0];
						y += dir[1];
					}
				}
			}
		}
	}
	return false;
}
bool FourxFourTTTBoard::is_draw(const bgf::Player<char>& player) const {
	return n_moves == MAX_MOVES && !is_win(player);
}
std::vector<bgf::Move<char>> FourxFourTTTBoard::get_valid_moves(char symbol) const {
	std::vector<bgf::Move<char>> valid_moves;
	const int moves_directions[4][2] = { {0, 1}, {1, 0}, {0, -1}, {-1, 0} }; // right, down, left, up
	for (int i = 0; i < rows; ++i) {
		for (int j = 0; j < columns; ++j) {
			if (board[i][j] == symbol) {
				for (const auto& dir : moves_directions) {
					int new_x = i + dir[0];
					int new_y = j + dir[1];
					if (in_bounds(new_x, new_y) && board[new_x][new_y] == BLANK) {
						valid_moves.emplace_back(new_x, new_y, symbol, i, j);
					}
				}
			}
		}
	}
	return valid_moves;
}

//--------------------- FourxFourTTTMinimaxPlayer ---------------------

FourxFourTTTMinimaxPlayer::FourxFourTTTMinimaxPlayer(std::string name, char symbol)
	: bgf::Player<char>(std::move(name), symbol, bgf::PlayerType::AI) {
}

char FourxFourTTTMinimaxPlayer::opponent_symbol() const {
	return (this->symbol == 'X') ? 'O' : 'X';
}

int FourxFourTTTMinimaxPlayer::minimax(bgf::Board<char>& sim_board, int depth, bool is_maximizing, int alpha, int beta) const {
	bgf::Player<char> self_probe(this->name, this->symbol, bgf::PlayerType::AI);
	bgf::Player<char> opp_probe("Opponent", opponent_symbol(), bgf::PlayerType::HUMAN);

	if (sim_board.is_win(self_probe)) return 100 - depth;
	if (sim_board.is_win(opp_probe)) return depth - 100;
	if (sim_board.is_draw(self_probe)) return 0;

	if (depth >= MAX_DEPTH) {
		return evaluate_board(sim_board);
	}

	char turn = is_maximizing ? this->symbol : opponent_symbol();
	std::vector<bgf::Move<char>> moves = sim_board.get_valid_moves(turn);
	if (moves.empty()) {
		return evaluate_board(sim_board);
	}

	if (is_maximizing) {
		int best_score = std::numeric_limits<int>::min();
		for (const auto& move : moves) {
			sim_board.update_board(move);
			best_score = std::max(best_score, minimax(sim_board, depth + 1, false, alpha, beta));
			sim_board.undo_move(move);

			alpha = std::max(alpha, best_score);
			if (alpha >= beta) break;
		}
		return best_score;
	}
	else {
		int best_score = std::numeric_limits<int>::max();
		for (const auto& move : moves) {
			sim_board.update_board(move);
			best_score = std::min(best_score, minimax(sim_board, depth + 1, true, alpha, beta));
			sim_board.undo_move(move);

			beta = std::min(beta, best_score);
			if (alpha >= beta) break;
		}
		return best_score;
	}
}

std::optional<bgf::Move<char>> FourxFourTTTMinimaxPlayer::choose_move() {
	const bgf::Board<char>* board = this->get_board_ptr();
	if (!board) return std::nullopt;

	std::unique_ptr<bgf::Board<char>> sim_board = board->clone();
	if (!sim_board) return std::nullopt;

	std::vector<bgf::Move<char>> candidates = sim_board->get_valid_moves(this->symbol);
	if (candidates.empty()) return std::nullopt;

	int best_score = std::numeric_limits<int>::min();
	std::optional<bgf::Move<char>> best_move = std::nullopt;

	for (const auto& move : candidates) {
		sim_board->update_board(move);
		int score = minimax(*sim_board, 0, false, best_score, std::numeric_limits<int>::max());
		sim_board->undo_move(move);

		if (score > best_score) {
			best_score = score;
			best_move = move;
		}
	}

	return best_move;
}

bool FourxFourTTTBoard::undo_move(const bgf::Move<char>& move) {
	if (!move.has_origin()) return false;
	int x = move.get_x();
	int y = move.get_y();
	int ox = move.get_origin()->first;
	int oy = move.get_origin()->second;
	char symbol = move.get_symbol();
	if (!in_bounds(x, y) || !in_bounds(ox, oy) || board[x][y] != symbol || board[ox][oy] != BLANK) return false;
	board[ox][oy] = symbol;  
	board[x][y] = BLANK;      
	--n_moves;
	return true;
}
int FourxFourTTTMinimaxPlayer::evaluate_board(const bgf::Board<char>& board) const {
	int score = 0;
	char opp = opponent_symbol();
	const int directions[4][2] = { {0, 1}, {1, 0}, {1, 1}, {1, -1} };

	for (int i = 0; i < board.get_rows(); ++i) {
		for (int j = 0; j < board.get_columns(); ++j) {
			for (const auto& dir : directions) {
				int mine = 0, rival = 0;
				bool valid = true;

				for (int k = 0; k < 3; ++k) {
					int x = i + k * dir[0];
					int y = j + k * dir[1];
					if (!board.in_bounds(x, y)) { valid = false; break; }
					char c = board.get_cell(x, y);
					if (c == symbol) ++mine;
					else if (c == opp) ++rival;
				}

				if (!valid) continue;
				if (mine == 2 && rival == 0) ++score;
				else if (rival == 2 && mine == 0) --score;
			}
		}
	}
	return score;
}
std::unique_ptr<bgf::Board<char>> FourxFourTTTBoard::clone() const {
	return std::make_unique<FourxFourTTTBoard>(*this);
}

//--------------------- FourxFourTTTUI ---------------------
FourxFourTTTUI::FourxFourTTTUI() : bgf::ConsoleUI<char>(4) {}

std::array<std::shared_ptr<bgf::Player<char>>, 2> FourxFourTTTUI::setup_players() {
	std::array<std::shared_ptr<bgf::Player<char>>, 2> players;
	for (int i = 0; i < 2; ++i) {
		std::string label = (i == 0) ? "Player 1" : "Player 2";
		std::string name = prompt_player_name(label);
		bgf::PlayerType type = prompt_player_type(label);
		char symbol = (i == 0) ? 'X' : 'O';
		if (type == bgf::PlayerType::HUMAN) {
			players[i] = std::make_shared<bgf::Player<char>>(name, symbol, type);
		}
		else if (type == bgf::PlayerType::RANDOM) {
			players[i] = std::make_shared<bgf::RandomPlayer<char>>(name, symbol);
		}
		else {
			players[i] = std::make_shared<FourxFourTTTMinimaxPlayer>(name, symbol);
		}
	}
	return players;
}

std::optional<bgf::Move<char>> FourxFourTTTUI::get_human_move(const bgf::Player<char>& player) {
	int new_x, new_y, x, y;
	std::cout << "Enter : fromRow fromCol toRow toCol (0-3): ";
	while(!(std::cin >> x >> y >> new_x >> new_y)) {
		std::cout << "Invalid input. Please enter the coordinates again (row and column, 0-3): ";
		std::cin.clear();
		std::cin.ignore(1000, '\n');
	}
	return std::make_optional<bgf::Move<char>>(bgf::Move<char>(new_x, new_y, player.get_symbol(), x, y));
}