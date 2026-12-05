#include "./lib/BoardGame_Framework.h"
#include "./games/infinityTTT.h"
#include "./games/numerical_TTT.h"
#include "./games/Obstacles_Tic_Tac_Toe.h"
#include <iostream>


int main() {
    while (true) {
        std::cout << "\n==============================\n"
            << "   FCAI Board Games Menu\n"
            << "==============================\n"
            << "1. Infinity X-O (3x3)\n"
            << "2. Numerical X-O (3x3)\n" 
            << "3. Obstacle X-O (3x3) \n"
            << "0. Exit\n"
            << "Choose a game: ";

        int choice;
        if (!(std::cin >> choice)) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            continue;
        }

        if (choice == 0) break;

    switch (choice) {
        case 1 : {
            auto ui = std::make_shared<XOConsoleUIInfinity>();
            auto board = std::make_shared<XOBoardInfinity>();
            auto players = ui->setup_players();
            bgf::GameEngine<char> game(board, players, ui);
            game.run();
            break;
        }
        case 2: {
            auto ui = std::make_shared<XOConsoleUINumerical>();
            auto board = std::make_shared<XONumericalBoard>();
            auto players = ui->setup_players();
            bgf::GameEngine<int> game(board, players, ui);
            game.run();
            break;
        }
        case 3: {
            auto ui = std::make_shared<Obs_console_UI>();
            auto board = std::make_shared<Obs_board>();
            auto players = ui->setup_players();
            bgf::GameEngine<char> game(board, players, ui);
            game.run();
            break;
        }
        default:
            std::cout << "Invalid choice. Try again.\n";
            break;
        }
    }
    return 0;
}
