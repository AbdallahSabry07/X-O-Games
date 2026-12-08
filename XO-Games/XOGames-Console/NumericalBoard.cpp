#include "NumericalBoard.h"
#include <algorithm>
#include <iostream>
#include <limits>

// ==================== NumericalBoard ====================

NumericalBoard::NumericalBoard() : bgf::Board<int>(3, 3, BLANK) {}

bool NumericalBoard::used_num(int number) const {
    for (int i = 0; i < 3; ++i) {
        for (int j = 0; j < 3; ++j) {
            if (board[i][j] == number) {
                return true;
            }
        }
    }
    return false;
}

bool NumericalBoard::update_board(const bgf::Move<int>& move) {
    int x = move.get_x();
    int y = move.get_y();
    int num = move.get_symbol();

    if (!in_bounds(x, y) || board[x][y] != BLANK) {
        return false;
    }

    if (num < 1 || num > 9 || used_num(num)) {
        return false;
    }

    bool Is_Player_1 = (n_moves % 2 == 0);
    if ((num % 2 == 0) == Is_Player_1) {
        return false;
    }

    board[x][y] = num;
    ++n_moves;
    return true;
}

bool NumericalBoard::undo_move(const bgf::Move<int>& move) {
    int x = move.get_x();
    int y = move.get_y();

    if (!in_bounds(x, y) || board[x][y] == BLANK) {
        return false;
    }

    board[x][y] = BLANK;
    --n_moves;
    return true;
}

bool NumericalBoard::is_win(const bgf::Player<int>& player) const {
    bool found = false;

    for (int i = 0; i < 3; ++i) {
        bool is_notblank_v = board[i][0] != 0 && board[i][1] != 0 && board[i][2] != 0;
        bool is_notblank_h = board[0][i] != 0 && board[1][i] != 0 && board[2][i] != 0;

        if ((is_notblank_v && (board[i][0] + board[i][1] + board[i][2] == 15)) || (is_notblank_h && (board[0][i] + board[1][i] + board[2][i] == 15))) {
            found = true;
        }
    }
    bool is_notblank_d1 = board[0][0] != 0 && board[1][1] != 0 && board[2][2] != 0;
    bool is_notblank_d2 = board[2][0] != 0 && board[1][1] != 0 && board[0][2] != 0;
    bool check_diagonal = (is_notblank_d1 && (board[0][0] + board[1][1] + board[2][2] == 15)) || (is_notblank_d2 && (board[0][2] + board[1][1] + board[2][0] == 15));

    if (!found && !check_diagonal) {
        return false;
    }

    bool Is_player_1 = (n_moves % 2 == 1);
    return Is_player_1 == (player.get_symbol() == 1);
}

bool NumericalBoard::is_draw(const bgf::Player<int>& player) const {
    return n_moves == 9 && !is_win(player);
}

std::unique_ptr<bgf::Board<int>> NumericalBoard::clone() const {
    return std::make_unique<NumericalBoard>(*this);
}

std::vector<bgf::Move<int>> NumericalBoard::get_valid_moves(int num) const {
    std::vector<bgf::Move<int>> moves;
    int remaining_cells = 9 - n_moves;
    moves.reserve(remaining_cells);

    bool Is_Player_1 = (num == 1 ? true : false);

    std::vector<int> odd = { 1,3,5,7,9 };
    std::vector<int> even = { 2,4,6,8 };
    std::vector<int> a;
    if (Is_Player_1) {
        a = odd;
    }
    else {
        a = even;
    }
    for (int x : a) {
        if (used_num(x)) {
            continue;
        }
        for (int i = 0; i < rows; ++i) {
            for (int j = 0; j < columns; ++j) {
                if (board[i][j] == BLANK) {
                    moves.emplace_back(i, j, x);
                }
            }
        }
    }
    return moves;
}

// ==================== NumericalPlayer ====================

NumericalPlayer::NumericalPlayer(std::string name, int symbol)
    : bgf::Player<int>(std::move(name), symbol, bgf::PlayerType::AI) {}

int NumericalPlayer::opponent_nums() const {
    return (this->symbol == 1) ? 2 : 1;
}

int NumericalPlayer::minimax(bgf::Board<int>& sim_board, int depth, bool is_maximizing) const {
    bgf::Player<int> self_probe(this->name, this->symbol, bgf::PlayerType::AI);
    bgf::Player<int> opp_probe("Opponent", opponent_nums(), bgf::PlayerType::HUMAN);

    if (sim_board.is_win(self_probe)) return 10 - depth;
    if (sim_board.is_win(opp_probe)) return depth - 10;
    if (sim_board.is_draw(self_probe)) return 0;
    if (depth >= MAX_DEPTH) return 0;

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
        for (const auto& move : sim_board.get_valid_moves(opponent_nums())) {
            sim_board.update_board(move);
            best_score = std::min(best_score, minimax(sim_board, depth + 1, true));
            sim_board.undo_move(move);
        }
        return best_score;
    }
}

std::optional<bgf::Move<int>> NumericalPlayer::choose_move() {
    const bgf::Board<int>* board = this->get_board_ptr();
    if (!board) return std::nullopt;

    std::unique_ptr<bgf::Board<int>> sim_board = board->clone();
    if (!sim_board) return std::nullopt;

    std::vector<bgf::Move<int>> candidates = sim_board->get_valid_moves(this->symbol);
    if (candidates.empty()) return std::nullopt;

    int best_score = std::numeric_limits<int>::min();
    std::optional<bgf::Move<int>> best_move = std::nullopt;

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

// ==================== NumericalConsoleUI ====================

NumericalConsoleUI::NumericalConsoleUI()
    : bgf::ConsoleUI<int>(3) {}

std::array<std::shared_ptr<bgf::Player<int>>, 2> NumericalConsoleUI::setup_players() {
    auto create_player = [this](const std::string& label, int symbol) -> std::shared_ptr<bgf::Player<int>> {
        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);

        switch (type) {
        case bgf::PlayerType::RANDOM:
            return std::make_shared<bgf::RandomPlayer<int>>(name, symbol);
        case bgf::PlayerType::AI:
            return std::make_shared<NumericalPlayer>(name, symbol);
        case bgf::PlayerType::HUMAN:
        default:
            return std::make_shared<bgf::Player<int>>(name, symbol, bgf::PlayerType::HUMAN);
        }
        };

    return {
        create_player("Player 1 Odd", 1),
        create_player("Player 2 Even", 2)
    };
}

std::optional<bgf::Move<int>> NumericalConsoleUI::get_human_move(const bgf::Player<int>& player) {
    int x, y, num;
    // bool Is_Player_1 = (player.get_symbol() == 1 ? true : false );

    std::cout << "\n" << player.get_name() << "\n Enter x and y (0 to 2) and ";

    if (player.get_symbol() == 1) {
        std::cout << "Choose Odd number (1 3 5 7 9): ";
    }
    else {
        std::cout << "Choose Even number (2 4 6 8): ";
    }

    while (!(std::cin >> x >> y >> num) || x < 0 || x > 2 || y < 0 || y > 2 || num < 1 || num > 9) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input.\n Enter x (0-2), y (0-2) and a number between 1 and 9 : ";
    }

    return bgf::Move<int>(x, y, num);
}