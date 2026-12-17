#include "SUS.h"

// ==================== SUSBoard ====================

    SUSboard::SUSboard() : bgf::Board<char>(3, 3, BLANK){

    };

    void SUSboard::update_win_points(int number_player){
        win_points[number_player]++;
        return;
    };

    int SUSboard::player_index(const bgf::Player<char>& player) const {
        if (player.get_symbol() == 'S'){
            return 0;
        }
        return 1;
    }

    bool SUSboard::update_board(const bgf::Move<char>& move) {
        int x = move.get_x();
        int y = move.get_y();
        char symbol = move.get_symbol();

        if (!in_bounds(x, y) || board[x][y] != BLANK){
            return false;
        }

        if (symbol != 'S' && symbol != 'U'){
            return false;
        }

        board[x][y] = symbol;
        calculate_points(symbol);
        ++n_moves;
        return true;
    }

    void SUSboard::calculate_points(char symbol) {
        int current_player = (symbol == 'S') ? 0 : 1;
        std::string SUS_word = "SUS";
        for (int i = 0; i < 3; ++i) {
            std::string h = "";
            h += toupper(board[i][0]);
            h += toupper(board[i][1]);
            h += toupper(board[i][2]);
            std::string v = "";
            v += toupper(board[0][i]);
            v += toupper(board[1][i]);
            v += toupper(board[2][i]);
            
            if (!check_table[i] && h == SUS_word) {
                SUSboard::check_table[i] = true;
                update_win_points(current_player);
            }
            if (!check_table[i+3] && v == SUS_word) {
                SUSboard::check_table[i+3] = true;
                update_win_points(current_player);
            }
        }
        std::string d1 = "";
        d1 += toupper(board[0][0]);
        d1 += toupper(board[1][1]);
        d1 += toupper(board[2][2]);
        
        if(!check_table[6] && d1 == SUS_word){
            SUSboard::check_table[6] = true;
            update_win_points(current_player);
        }

        std::string d2 = "";
        d2 += toupper(board[0][2]);
        d2 += toupper(board[1][1]);
        d2 += toupper(board[2][0]);
        if(!check_table[7] && d2 == SUS_word){
            SUSboard::check_table[7] = true;
            update_win_points(current_player);
        }
        return;
    }

    bool SUSboard::is_win(const bgf::Player<char>& player) const {
        int turn = player_index(player);
        if (n_moves == 9 && win_points[turn] > win_points[1 - turn]){
            return true;
        }
        return false;
    }
    bool SUSboard::is_lose(const bgf::Player<char>& player) const {
        int turn = player_index(player);
        if (n_moves == 9 && win_points[turn] < win_points[1 - turn]){
            return true;
        }
        return false;
    }

    bool SUSboard::is_draw(const bgf::Player<char>& player) const {
        if (n_moves == 9 && win_points[0] == win_points[1]){
            return true;
        }
        return false;
    }

    bool SUSboard::undo_move(const bgf::Move<char>& move) {
        int x = move.get_x();
        int y = move.get_y();

        if (!in_bounds(x, y) || board[x][y] == BLANK) {
            return false;
        }

        board[x][y] = BLANK;
        --n_moves;
        return true;
    }

    std::unique_ptr<bgf::Board<char>> SUSboard::clone() const {
        return std::make_unique<SUSboard>(*this);
    }

    std::vector<bgf::Move<char>> SUSboard::get_valid_moves(char symbol) const {
        std::vector<bgf::Move<char>> moves;
        moves.reserve(9 - n_moves);

        for (int i = 0; i < rows; ++i) {
            for (int j = 0; j < columns; ++j) {
                if (board[i][j] == BLANK) {
                    moves.emplace_back(i, j, symbol);
                }
            }
        }
        return moves;
    }


    // ==================== SUSConsole ====================

    SUSConsole::SUSConsole() : bgf::ConsoleUI<char>(3){

    }
    
    std::array<std::shared_ptr<bgf::Player<char>>, 2> SUSConsole::setup_players() {
        auto create_player = [this](const std::string& label, char symbol) -> std::shared_ptr<bgf::Player<char>> {
            std::string name = prompt_player_name(label);
            bgf::PlayerType type = prompt_player_type(label);

            switch (type) {
                case bgf::PlayerType::AI:
                case bgf::PlayerType::RANDOM:
                    return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);
                case bgf::PlayerType::HUMAN:
                default:
                    return std::make_shared<bgf::Player<char>>(name, symbol, bgf::PlayerType::HUMAN);
            }
        };

        char letter;
        std::cout << "Player 1, choose your letter (S or U): ";
        while (!(std::cin >> letter) || (toupper(letter) != 'S' && toupper(letter) != 'U')) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Invalid choice. Enter S or U: ";
        }
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

        char first = toupper(letter);
        char second = (first == 'S') ? 'U' : 'S';

        return {
            create_player("Player 1", first),
            create_player("Player 2", second)
        };
    }

    std::optional<bgf::Move<char>> SUSConsole::get_human_move(const bgf::Player<char>& player) {
        int x, y;
        std::cout << "\n" << player.get_name() << " (" << player.get_symbol() << "), Enter x and y (0 to 2): ";

        while (!(std::cin >> x >> y) || x < 0 || x > 2 || y < 0 || y > 2) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Invalid input. Enter x and y (0 to 2): ";
        }

        return bgf::Move<char>(x, y, player.get_symbol());
    }
