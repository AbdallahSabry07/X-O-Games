#include "MoveHistory.h"

void MoveHistory::add_mark(int row, int col) {
	history.push(std::make_pair(row, col));
}

std::optional<std::pair<int, int>> MoveHistory::get_oldest() const {
	if (!history.empty()) {
		return history.front();
	}
	return std::nullopt;
}

void MoveHistory::remove_oldest() {
	if (!history.empty()) {
		history.pop();
	}
}

int MoveHistory::size() const {
	return static_cast<int> (history.size());
}

bool MoveHistory::isEmpty() const {
	return history.empty();
}
