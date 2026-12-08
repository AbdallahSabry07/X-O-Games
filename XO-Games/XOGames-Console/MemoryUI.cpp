#include "MemoryUI.h"

#include<iostream>
#include<limits>
#include<string>

MemoryUI::MemoryUI() : bgf::ConsoleUI<char>(3) {}

	std::array<std::shared_ptr<bgf::Player<char>>,2> MemoryUI::setup_players() {
		std::array<std::shared_ptr<bgf::Player<char>>, 2> players;
		for (int i = 0; i < 2; ++i) {
			std::string label = (i == 0) ? "Player 1" : "Player 2";
			std::string name = prompt_player_name(label);
			bgf::PlayerType type = prompt_player_type(label);
			char symbol = (i == 0) ? 'X' : 'O';
			if (type == bgf::PlayerType::HUMAN) {
				players[i] = std::make_shared<bgf::Player<char>>(name, symbol, type);
			}
			else if (type == bgf::PlayerType::RANDOM) {
				players[i] = std::make_shared<bgf::RandomPlayer<char>>(name, symbol);
			}
			else {
                std::cout << "AI player type is not implemented yet. Defaulting to Human.\n";
				players[i] = std::make_shared<bgf::Player<char>>(name, symbol, bgf::PlayerType::HUMAN);
			}
		}
		return players;
	}
	
	std::optional<bgf::Move<char>>MemoryUI::get_human_move(const bgf::Player<char>& player) {
		int x, y;
		std::cout << '\n' << player.get_name() << "'s turn (" << player.get_symbol() << "). Enter row and column (0-2): ";
		while (!(std::cin >> x >> y) || x < 0 || x > 2 || y < 0 || y > 2) {
			std::cin.clear();
			std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
			std::cout << "Invalid input. Enter row and column (0-2): ";
		}
		return std::make_optional(bgf::Move<char>(x, y, player.get_symbol()));
	}