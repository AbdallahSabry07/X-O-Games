#include "word.h"
#include <algorithm>
#include <iostream>
#include <limits>

using namespace bgf;
using namespace std;

// ===========Board========
WordBoard::WordBoard():Board<char>(3, 3, BLANK){}

bool WordBoard::update_board(const Move<char>& move) {
	int x = move.get_x();
	int y = move.get_y();
	char symbol = move.get_symbol();
	//handle all letters

	if (!in_bounds(x, y) || board[x][y] != BLANK) return false;

	board[x][y] = symbol;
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
bool WordBoard::is_win(const Player<char>& player) const {
	char s = player.get_symbol();

	
}
bool WordBoard::is_draw(const bgf::Player<char>& player) const {
	return n_moves == 9 && !is_win(player);
}