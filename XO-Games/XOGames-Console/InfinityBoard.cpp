#include "infinityboard.h"

InfinityBoard::InfinityBoard(): bgf::Board<char>(3, 3, BLANK) {
}

bool InfinityBoard::update_board(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    char sym = move.get_symbol();
    if (!in_bounds(x, y) || board[x][y] != BLANK) {
        return false;
    }
    
    if (sym != 'X' && sym != 'O') {
        return false;
    }
    int player = (sym == 'X') ? 0 : 1;
    MoveRecord r{ player, x, y, false, 0, 0 };

    board[x][y] = sym;

    timer[player].push_back({x, y});

    if(timer[player].size() > MAX_MARKS){
        std::pair<int,int> old = timer[player].front();

        board[old.first][old.second] = BLANK;
        timer[player].pop_front();

        r.removed = true;
        r.old_x = old.first;
        r.old_y = old.second;
    }

    history.push_back(r);
    ++n_moves;
    return true;
}

bool InfinityBoard::undo_move(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    char sym = move.get_symbol();
    
    if (!in_bounds(x, y) || board[x][y] == BLANK) {
        return false;
    }
    if (history.empty()) {
        return false;
    }

    MoveRecord r = history.back();
    history.pop_back();

    board[r.x][r.y] = BLANK;
    timer[r.player].pop_back();  

    if (r.removed) {
        board[r.old_x][r.old_y] = sym;
        timer[r.player].push_front({r.old_x, r.old_y});
    }

    --n_moves;
    num_step++;
    return true;
}

std::unique_ptr<bgf::Board<char>> InfinityBoard::clone() const {
    return std::make_unique<InfinityBoard>(*this);
}

std::vector<bgf::Move<char>> InfinityBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;
    moves.reserve(9);

    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < columns; ++j) {
            if (board[i][j] == BLANK) {
                moves.emplace_back(i, j, symbol);
            }
        }
    }
    return moves;
}
