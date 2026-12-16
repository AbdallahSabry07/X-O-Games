#pragma once
#include <queue>
#include <utility>
#include <utility>
#include <optional>

class MoveHistory {
private:
    std::queue<std::pair<int, int>> history;

public:
    void add_mark(int row, int col);
    std::optional<std::pair<int, int>> get_oldest() const;
    int size() const;
    void remove_oldest();
    bool isEmpty() const;
};