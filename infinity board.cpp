#include "InfinityBoard.h"

using bgf::Move;

InfinityBoard::InfinityBoard() : bgf::Board<char>(3, 3, BLANK) {}

bool InfinityBoard::update_board(const Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    char s = move.get_symbol();

    if (!in_bounds(x, y)) return false;
    if (s != 'X' && s != 'O') return false;
    if (board[x][y] != BLANK) return false;

    board[x][y] = s;
    ++n_moves;
    history.add_mark(x, y);

    if (has_line(s)) return true;

    if (history.size() > MAX_MARKS) {
        auto [ox, oy] = history.get_oldest();
        history.remove_oldest();
        board[ox][oy] = BLANK;
    }
    return true;
}

std::vector<Move<char>> InfinityBoard::get_valid_moves(char symbol) const {
    std::vector<Move<char>> moves;
    for (int i = 0; i < rows; ++i)
        for (int j = 0; j < columns; ++j)
            if (board[i][j] == BLANK) moves.emplace_back(i, j, symbol);
    return moves;
}

std::optional<std::pair<int, int>> InfinityBoard::next_to_vanish() const {
    if (history.size() >= MAX_MARKS) return history.get_oldest();
    return std::nullopt;
}