#include "Diamond_Game.hpp"
#include <algorithm>
#include <cmath>

DiamondBoard::DiamondBoard() : bgf::Board<char>(5, 5, BLOCKED) {
    for (int i = 0; i < 5; ++i)
        for (int j = 0; j < 5; ++j)
            if (std::abs(i - 2) + std::abs(j - 2) <= 2) board[i][j] = BLANK;
}

bool DiamondBoard::update_board(const bgf::Move<char>& move) {
    int x = move.get_x(), y = move.get_y();
    if (!in_bounds(x, y) || board[x][y] != BLANK) return false;
    board[x][y] = move.get_symbol();
    n_moves++;
    return true;
}

bool DiamondBoard::is_win(const bgf::Player<char>& player) const {
    char s = player.get_symbol();
    int dr[4] = { 0, 1, 1, 1 }, dc[4] = { 1, 0, 1, -1 };
    std::vector<int> dir3, dir4;

    for (int r = 0; r < 5; ++r) {
        for (int c = 0; c < 5; ++c) {
            if (board[r][c] != s) continue;
            for (int d = 0; d < 4; ++d) {
                if (in_bounds(r + 2 * dr[d], c + 2 * dc[d]) &&
                    board[r + dr[d]][c + dc[d]] == s &&
                    board[r + 2 * dr[d]][c + 2 * dc[d]] == s)
                    dir3.push_back(d);

                if (in_bounds(r + 3 * dr[d], c + 3 * dc[d]) &&
                    board[r + dr[d]][c + dc[d]] == s &&
                    board[r + 2 * dr[d]][c + 2 * dc[d]] == s &&
                    board[r + 3 * dr[d]][c + 3 * dc[d]] == s)
                    dir4.push_back(d);
            }
        }
    }

    for (int d3 : dir3)
        for (int d4 : dir4)
            if (d3 != d4) return true;

    return false;
}

bool DiamondBoard::is_draw(const bgf::Player<char>& player) const {
    return n_moves == 13 && !is_win(player);
}

bool DiamondBoard::undo_move(const bgf::Move<char>& move) {
    int x = move.get_x(), y = move.get_y();
    if (!in_bounds(x, y) || board[x][y] == BLANK || board[x][y] == BLOCKED) return false;
    board[x][y] = BLANK;
    n_moves--;
    return true;
}

std::unique_ptr<bgf::Board<char>> DiamondBoard::clone() const {
    return std::make_unique<DiamondBoard>(*this);
}

std::vector<bgf::Move<char>> DiamondBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;
    for (int i = 0; i < 5; ++i)
        for (int j = 0; j < 5; ++j)
            if (board[i][j] == BLANK) moves.emplace_back(i, j, symbol);
    return moves;
}

// ---------------- UI ----------------
std::array<std::shared_ptr<bgf::Player<char>>, 2> DiamondConsoleUI::setup_players() {
    std::cout << "=== Diamond Tic-Tac-Toe (Line of 3 + Line of 4 in different directions!) ===\n";
    std::array<std::shared_ptr<bgf::Player<char>>, 2> players;
    char syms[2] = { 'X', 'O' };

    for (int i = 0; i < 2; ++i) {
        std::string label = "Player " + std::to_string(i + 1) + " (" + syms[i] + ")";
        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);

        if (type == bgf::PlayerType::RANDOM)
            players[i] = std::make_shared<bgf::RandomPlayer<char>>(name, syms[i]);
        else if (type == bgf::PlayerType::AI)
            players[i] = std::make_shared<DiamondMinimaxPlayer>(name, syms[i]);
        else
            players[i] = std::make_shared<bgf::Player<char>>(name, syms[i], bgf::PlayerType::HUMAN);
    }
    return players;
}

std::optional<bgf::Move<char>> DiamondConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int x, y;
    std::cout << player.get_name() << " (" << player.get_symbol() << ") enter row col (0-4): ";
    if (!(std::cin >> x >> y)) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        return std::nullopt;
    }
    return bgf::Move<char>(x, y, player.get_symbol());
}

void DiamondConsoleUI::display_board_matrix(const std::vector<std::vector<char>>& matrix) const {
    std::cout << "\n     0   1   2   3   4\n";
    for (int i = 0; i < 5; ++i) {
        std::cout << " " << i << " ";
        for (int j = 0; j < 5; ++j)
            std::cout << (matrix[i][j] == '#' ? "    " : std::string(" [") + matrix[i][j] + "]");
        std::cout << "\n";
    }
    std::cout << "\n";
}

// ---------------- Smart AI ----------------
DiamondMinimaxPlayer::DiamondMinimaxPlayer(std::string name, char symbol)
    : bgf::Player<char>(name, symbol, bgf::PlayerType::AI) {}

char DiamondMinimaxPlayer::opponent_symbol() const {
    return (symbol == 'X') ? 'O' : 'X';
}

int DiamondMinimaxPlayer::minimax(bgf::Board<char>& sim_board, int depth, bool is_maximizing) const {
    char curr_sym = is_maximizing ? symbol : opponent_symbol();
    char prev_sym = is_maximizing ? opponent_symbol() : symbol;
    bgf::Player<char> curr_p("", curr_sym, bgf::PlayerType::AI);
    bgf::Player<char> prev_p("", prev_sym, bgf::PlayerType::AI);

    // لو الخصم (اللي لسه لاعب) كسب -> نتيجة سالبة للاعب الحالي
    if (sim_board.is_win(prev_p)) return -(100 - depth);
    if (sim_board.is_draw(curr_p)) return 0;

    // حد أقصى للعمق 4 عشان السرعة + أفضلية لخانة المنتصف (2,2)
    if (depth >= 4) {
        char center = sim_board.get_cell(2, 2);
        return (center == curr_sym) ? 5 : (center == prev_sym ? -5 : 0);
    }

    int best = -1000;
    for (const auto& m : sim_board.get_valid_moves(curr_sym)) {
        sim_board.update_board(m);
        best = std::max(best, -minimax(sim_board, depth + 1, !is_maximizing));
        sim_board.undo_move(m);
    }
    return best;
}

std::optional<bgf::Move<char>> DiamondMinimaxPlayer::choose_move() {
    if (!boardPtr) return std::nullopt;
    auto sim = boardPtr->clone();
    int best_score = -1000;
    std::optional<bgf::Move<char>> best_move;

    for (const auto& m : sim->get_valid_moves(symbol)) {
        sim->update_board(m);
        int score = -minimax(*sim, 0, false);
        sim->undo_move(m);
        if (score > best_score) {
            best_score = score;
            best_move = m;
        }
    }
    return best_move;
}