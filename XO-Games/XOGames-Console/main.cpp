#include "BoardGame_Framework.h"
#include "NumericalBoard.h"
#include "NumericalUI.h"
#include "MemoryBoard.h"
#include "MemoryUI.h"
#include "FiveByFiveTTT.h"
#include "FourxFourTTT.h"
#include "diamond.h"
#include "FourInARow.h"
#include "misere.h"
#include "pyramid.h"
#include "SUS.h"
#include "word.h"
#include "XO_Game.h"
#include "SUS.h"
#include "FourInARow.h"
#include "InfinityBoard.h"
#include <iostream>


void play_xo() {
	auto ui = std::make_shared<XOConsoleUI>();
	auto board = std::make_shared<XOBoard>();
	auto players = ui->setup_players();
	bgf::GameEngine<char> game(board, players, ui);
	game.run();
}

void play_Numerical() {
    auto ui = std::make_shared<NumericalUI>();
    auto board = std::make_shared<NumericalBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<int> game(board, players, ui);
    game.run();
}

void play_memory()
{
    auto ui = std::make_shared<MemoryUI>();
    auto board = std::make_shared<MemoryBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void play_SUS() {
	auto ui = std::make_shared<SUSConsole>();
	auto board = std::make_shared<SUSboard>();
	auto players = ui->setup_players();
	bgf::GameEngine<char> game(board, players, ui);
	game.run();
}

void play_misere() {
	auto ui = std::make_shared<MisereConsoleUI>();
	auto board = std::make_shared<MisereBoard>();
	auto players = ui->setup_players();
	bgf::GameEngine<char> game(board, players, ui);
	game.run();
}

void play_word() {
	auto ui = std::make_shared<WordUI>();
	auto board = std::make_shared<WordBoard>();
	auto players = ui->setup_players();
	bgf::GameEngine<char> game(board, players, ui);
	game.run();
}

void play_4x4TTT() {
	auto ui = std::make_shared<FourxFourTTTUI>();
	auto board = std::make_shared<FourxFourTTTBoard>();
	auto players = ui->setup_players();
	bgf::GameEngine<char> game(board, players, ui);
	game.run();
}

void play_5x5TTT() {
	auto ui = std::make_shared<FiveByFiveUI>();
	auto board = std::make_shared<FiveByFiveBoard>();
	auto players = ui->setup_players();
	bgf::GameEngine<char> game(board, players, ui);
	game.run();
	std::cout << '(' << "X: " << board->count_player_sequences('X')
		<< "  O: " << board->count_player_sequences('O') << ')' << "\n";
}

void play_diamond() {
auto ui = std::make_shared<DiamondConsoleUI>();
	auto board = std::make_shared<DiamondBoard>();
	auto players = ui->setup_players();
	bgf::GameEngine<char> game(board, players, ui);
	game.run();
}

void play_four_in_a_row() {
	auto ui = std::make_shared<FourInARowConsole>();
	auto board = std::make_shared<FourInARowBoard>();
	auto players = ui->setup_players();
	bgf::GameEngine<char> game(board, players, ui);
	game.run();
}

void play_pyramid() {
	auto ui = std::make_shared<PyramidUI>();
	auto board = std::make_shared<PyramidBoard>();
	auto players = ui->setup_players();
	bgf::GameEngine<char> game(board, players, ui);
	game.run();
}

void play_infinity_xo() {
    auto ui = std::make_shared<InfinityUI>();
    auto board = std::make_shared<InfinityBoard>();
    auto players = ui->setup_players();
    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

int main() {
    while (true) {
        std::cout << "\n==============================\n"
			<< "Welcome to the FCAI Tic-Tac-Toe Game hub!\n"
			<< "Pick a game from below:\n"
			<< "==============================\n\n"
			<< "------------------------------\n"
			<< "~~(3x3) GAMES~~\n"
			<< "------------------------------\n"
            << "1. XO Game (3x3)\n"
            << "2. Numerical Tic-Tac-Toe (3x3)\n"
            << "3. Memory Tic-Tac-Toe (3x3)\n"
            << "4. SUS (3x3)\n"
			<< "5. Misere Tic-Tac-Toe (3x3)\n"
			<< "6. Word Tic-Tac-Toe (3x3)\n"
			<< "7. To be added (group game)\n"
			<< "------------------------------\n"
			<< "~~(4x4) & (5x5) GAMES~~\n"
			<< "------------------------------\n"
			<< "8. 4x4 Tic-Tac-Toe\n"
			<< "9. 5x5 Tic-Tac-Toe\n"
			<< "10. Diamond Tic-Tac-Toe (5x5)\n"
			<< "------------------------------\n"
			<< "~~COMPLEX-CELL GAMES~~\n"
			<< "------------------------------\n"
			<< "11. Four-in-a-row (6x7)\n"
			<< "12. Pyramid Tic-Tac-Toe\n"
			<< "13. Infinity Tic-Tac-Toe\n"
			<< "------------------------------\n"
            << "0. Exit\n"
			<< "------------------------------\n"
            << "Choose a game: ";

        int choice;
        if (!(std::cin >> choice)) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            continue;
        }

        if (choice == 0) break;

        switch (choice) {
        case 1:
            play_xo();
            break;
        case 2:
			play_Numerical();
			break;
        case 3:
            play_memory();
            break;
		case 4:
			play_SUS();
			break;
		case 5:
			play_misere();
			break;
		case 6:
			play_word();
			break;
		case 7:
			play_infinity_xo();
			break;
		case 8:
			play_4x4TTT();
			break;
		case 9:
			play_5x5TTT();
			break;
		case 10:
			play_diamond();
			break;
		case 11:
			play_four_in_a_row();
			break;
		case 12:
			play_pyramid();
			break;
		case 13:
			play_infinity_xo();
			break;
        default:
            std::cout << "Invalid choice. Try again.\n";
            break;
        }
    }
    return 0;
}