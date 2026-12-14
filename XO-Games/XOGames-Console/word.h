#pragma once
#include "BoardGame_Framework.h" // Your bgf header
#include <array>
#include <memory>
#include <optional>
#include <string>
#include <vector>
#include <unordered_set>
#include <random>

//======= Word TTT Board =========
class WordBoard : public bgf::Board<char> {
private:
    static constexpr char BLANK = ' ';
    std::unordered_set<std::string> dictionary; //a variable to store the file's contents in
public:
    WordBoard();

    bool update_board(const bgf::Move<char>& move) override;
    bool undo_move(const bgf::Move<char>& move) override;
    bool is_win(const bgf::Player<char>& player) const override;
    bool is_draw(const bgf::Player<char>& player) const override;

    std::unique_ptr<bgf::Board<char>> clone() const override;
    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;
    
    void readFile(); //a method that reads the attached file "dic.txt"
    bool isValidWord(const std::string& playerInput) const; //a method to check word's validation
};

//========= Word TTT Smart AI ===========
class WordAI : public bgf::Player<char> {
private:
    int max_depth;
    std::mt19937 rng{ std::random_device{}() }; // random number generator
    int search(WordBoard& b, int depth, bool maximizing) const;
public:
    WordAI(std::string name, char symbol, int max_depth = 2);
    std::optional<bgf::Move<char>> choose_move() override;
};

//========= Word TTT UI ===========

class WordUI :public bgf::ConsoleUI<char> {
public:
    WordUI();
    std ::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players()override;
    std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override;
};
