#include "infinityboard.h"

bool InfinityBoard::is_win(const bgf::Player<char>& player) const {
    char s = player.get_symbol();

    for (int i = 0; i < 3; ++i) {
        if ((board[i][0] == s && board[i][1] == s && board[i][2] == s) || (board[0][i] == s && board[1][i] == s && board[2][i] == s)) {
            return true;
        }
    }
    bool d1 = (board[0][0] == s && board[1][1] == s && board[2][2] == s);
    bool d2 = (board[0][2] == s && board[1][1] == s && board[2][0] == s);
    return d1 || d2;
}

bool InfinityBoard::is_draw(const bgf::Player<char>& player) const {
    if (num_step >= 500){
        return true;
    }
    return false;
}
