#include "InfinityUI.h"

using namespace std;
using namespace bgf;

InfinityUI::InfinityUI() :ConsoleUI<char>(3) {}

array<shared_ptr<Player<char>>, 2> InfinityUI::setup_players()
{
    auto create_player = [this](const string& label, char symbol) -> shared_ptr<Player<char>>{
        string name = prompt_player_name(label);
        PlayerType type = prompt_player_type(label);

        switch (type) {
        case PlayerType::RANDOM:
            return make_shared<RandomPlayer<char>>(name, symbol);
        case PlayerType::AI:
            cout << "No Smart AI implemented for this game. Defaulting to Human..";
        case PlayerType::HUMAN:
        default:
            return make_shared<Player<char>>(name, symbol,PlayerType::HUMAN);
        }
    };

    return {
        create_player("Player X", 'X'),
        create_player("Player O", 'O')
    };
}

optional<Move<char>> InfinityUI::get_human_move(const Player<char>& player)
{
    int x, y;
    cout << "\n" << player.get_name() << " (" << player.get_symbol()
        << "), enter x and y (0 to 2): ";

    while (!(cin >> x >> y) || x < 0 || x > 2 || y < 0 || y > 2) {
        cin.clear();
        cin.ignore(numeric_limits<std::streamsize>::max(), '\n');
        cout << "Invalid input. Please enter two numbers between 0 and 2: ";
    }

    return bgf::Move<char>(x, y, player.get_symbol());
}
