#pragma once
#include <queue>
#include <utility>
#include <utility>
#include <optional>

class MoveHistory {
private:
    std::queue<std::pair<int, int>> history;

public:
    void addMove(int row, int col);
    std::optional<std::pair<int, int>> getOldest() const;
    int size() const;
    void removeOldest();
    bool isEmpty() const;
};