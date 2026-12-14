#include "Misere_Game.hpp"
#include <algorithm>

MisereBoard::MisereBoard() : bgf::Board<char>(3, 3, BLANK) {}

bool MisereBoard::update_board(const bgf::Move<char>& move) {
    int x = move.get_x(), y = move.get_y();
    if (!in_bounds(x, y) || board[x][y] != BLANK) return false;
    board[x][y] = move.get_symbol();
    n_moves++;
    return true;
}

bool MisereBoard::is_win(const bgf::Player<char>&) const {
    return false;
}

bool MisereBoard::is_lose(const bgf::Player<char>& player) const {
    char s = player.get_symbol();
    for (int i = 0; i < 3; ++i) {
        if ((board[i][0] == s && board[i][1] == s && board[i][2] == s) ||
            (board[0][i] == s && board[1][i] == s && board[2][i] == s)) return true;
    }
    return (board[0][0] == s && board[1][1] == s && board[2][2] == s) ||
           (board[0][2] == s && board[1][1] == s && board[2][0] == s);
}

bool MisereBoard::is_draw(const bgf::Player<char>& player) const {
    return n_moves == 9 && !is_lose(player);
}

bool MisereBoard::undo_move(const bgf::Move<char>& move) {
    int x = move.get_x(), y = move.get_y();
    if (!in_bounds(x, y) || board[x][y] == BLANK) return false;
    board[x][y] = BLANK;
    n_moves--;
    return true;
}

std::unique_ptr<bgf::Board<char>> MisereBoard::clone() const {
    return std::make_unique<MisereBoard>(*this);
}

std::vector<bgf::Move<char>> MisereBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;
    for (int i = 0; i < 3; ++i)
        for (int j = 0; j < 3; ++j)
            if (board[i][j] == BLANK) moves.emplace_back(i, j, symbol);
    return moves;
}

// ---------------- UI ----------------
std::array<std::shared_ptr<bgf::Player<char>>, 2> MisereConsoleUI::setup_players() {
    std::cout << "=== Misere Tic-Tac-Toe (Avoid 3 in a row!) ===\n";
    std::array<std::shared_ptr<bgf::Player<char>>, 2> players;
    char syms[2] = { 'X', 'O' };

    for (int i = 0; i < 2; ++i) {
        std::string label = "Player " + std::to_string(i + 1) + " (" + syms[i] + ")";
        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);

        if (type == bgf::PlayerType::RANDOM)
            players[i] = std::make_shared<bgf::RandomPlayer<char>>(name, syms[i]);
        else if (type == bgf::PlayerType::AI)
            players[i] = std::make_shared<MisereMinimaxPlayer>(name, syms[i]);
        else
            players[i] = std::make_shared<bgf::Player<char>>(name, syms[i], bgf::PlayerType::HUMAN);
    }
    return players;
}

std::optional<bgf::Move<char>> MisereConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int x, y;
    std::cout << player.get_name() << " (" << player.get_symbol() << ") enter row col (0-2): ";
    if (!(std::cin >> x >> y)) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        return std::nullopt;
    }
    return bgf::Move<char>(x, y, player.get_symbol());
}

// ---------------- Smart AI ----------------
MisereMinimaxPlayer::MisereMinimaxPlayer(std::string name, char symbol)
    : bgf::Player<char>(name, symbol, bgf::PlayerType::AI) {}

char MisereMinimaxPlayer::opponent_symbol() const {
    return (symbol == 'X') ? 'O' : 'X';
}

int MisereMinimaxPlayer::minimax(bgf::Board<char>& sim_board, int depth, bool is_maximizing) const {
    char curr_sym = is_maximizing ? symbol : opponent_symbol();
    bgf::Player<char> curr_p("", curr_sym, bgf::PlayerType::AI);
    bgf::Player<char> prev_p("", is_maximizing ? opponent_symbol() : symbol, bgf::PlayerType::AI);

    
    if (sim_board.is_lose(prev_p)) return 10 - depth;
    if (sim_board.is_draw(curr_p)) return 0;

    int best = -1000;
    for (const auto& m : sim_board.get_valid_moves(curr_sym)) {
        sim_board.update_board(m);
        best = std::max(best, -minimax(sim_board, depth + 1, !is_maximizing));
        sim_board.undo_move(m);
    }
    return best;
}

std::optional<bgf::Move<char>> MisereMinimaxPlayer::choose_move() {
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