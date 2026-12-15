#include "pyramid.h"
#include <iostream>
#include <limits>
#include <string>
#include <algorithm>

PyramidBoard::PyramidBoard() : bgf::Board<char>(3, 5, BLANK) {
	// Initialize the unplayable cells
	board[0][0] = unplayableCell;
	board[0][1] = unplayableCell;
	board[0][3] = unplayableCell;
	board[0][4] = unplayableCell;
	board[1][0] = unplayableCell;
	board[1][4] = unplayableCell;
}

bool PyramidBoard::update_board(const bgf::Move<char>& move) {
	int x = move.get_x();
	int y = move.get_y();
	char symbol = move.get_symbol();
	if (!in_bounds(x, y) || board[x][y] != BLANK ) return false;
	board[x][y] = symbol;
	n_moves++;
	return true;
}

bool PyramidBoard::is_win(const bgf::Player<char>& player) const {
	char symbol = player.get_symbol();
	for (const auto& line : winningCombinations) {
		if (board[line[0].first][line[0].second] == symbol &&
			board[line[1].first][line[1].second] == symbol &&
			board[line[2].first][line[2].second] == symbol) {
			return true;
		}
	}
	return false;
}

bool PyramidBoard::is_draw(const bgf::Player<char>& player) const {
	return n_moves == 9 && !is_win(player);
}

std::vector<bgf::Move<char>> PyramidBoard::get_valid_moves(char symbol) const {
	std::vector<bgf::Move<char>> valid_moves;
	for (int i = 0; i < rows; ++i) {
		for (int j = 0; j < columns; ++j) {
			if (board[i][j] == BLANK) {
				valid_moves.emplace_back(i, j, symbol);
			}
		}
	}
	return valid_moves;
}

//--------------------- PyramidMinimaxPlayer ---------------------
PyramidMinimaxPlayer::PyramidMinimaxPlayer(std::string name, char symbol)
    : bgf::Player<char>(std::move(name), symbol, bgf::PlayerType::AI) {
}

char PyramidMinimaxPlayer::opponent_symbol() const {
    return (this->symbol == 'X') ? 'O' : 'X';
}

int PyramidMinimaxPlayer::minimax(bgf::Board<char>& sim_board, int depth, bool is_maximizing) const {
    bgf::Player<char> self_probe(this->name, this->symbol, bgf::PlayerType::AI);
    bgf::Player<char> opp_probe("Opponent", opponent_symbol(), bgf::PlayerType::HUMAN);

    if (sim_board.is_win(self_probe)) return 10 - depth;
    if (sim_board.is_win(opp_probe)) return depth - 10;
    if (sim_board.is_draw(self_probe)) return 0;

    if (is_maximizing) {
        int best_score = std::numeric_limits<int>::min();
        for (const auto& move : sim_board.get_valid_moves(this->symbol)) {
            sim_board.update_board(move);
            best_score = std::max(best_score, minimax(sim_board, depth + 1, false));
            sim_board.undo_move(move);
        }
        return best_score;
    }
    else {
        int best_score = std::numeric_limits<int>::max();
        for (const auto& move : sim_board.get_valid_moves(opponent_symbol())) {
            sim_board.update_board(move);
            best_score = std::min(best_score, minimax(sim_board, depth + 1, true));
            sim_board.undo_move(move);
        }
        return best_score;
    }
}
 
std::optional<bgf::Move<char>> PyramidMinimaxPlayer::choose_move() {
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
        int score = minimax(*sim_board, 0, false);
        sim_board->undo_move(move);

        if (score > best_score) {
            best_score = score;
            best_move = move;
        }
    }

    return best_move;
}


bool PyramidBoard::undo_move(const bgf::Move<char>& move) {
	int x = move.get_x();
	int y = move.get_y();
	if (!in_bounds(x, y) || board[x][y] == BLANK || board[x][y] == unplayableCell) return false;
	board[x][y] = BLANK;
	--n_moves;
	return true;
}

std::unique_ptr<bgf::Board<char>> PyramidBoard::clone() const {
	return std::make_unique<PyramidBoard>(*this);
}

//--------------------- PyramidUI ---------------------

PyramidUI::PyramidUI() : bgf::ConsoleUI<char>(3) {}

std::array<std::shared_ptr<bgf::Player<char>>, 2> PyramidUI::setup_players() {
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
			players[i] = std::make_shared<PyramidMinimaxPlayer>(name, symbol);
		}
	}
	return players;
}

std::optional<bgf::Move<char>> PyramidUI::get_human_move(const bgf::Player<char>& player) {
	int x, y;
	std::cout << '\n' << player.get_name() << "'s turn (" << player.get_symbol() << "). Enter row and column (0-2 for row, 0-4 for column): ";
	while (!(std::cin >> x >> y) || x < 0 || x > 2 || y < 0 || y > 4) {
		std::cin.clear();
		std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
		std::cout << "Invalid input. Enter row and column (0-2 for row, 0-4 for column): ";
	}
	return std::make_optional(bgf::Move<char>(x, y, player.get_symbol()));
}






