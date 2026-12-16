#include "./lib/BoardGame_Framework.h"
#include "./games/infinityTTT.h"
#include "./games/numerical_TTT.h"
#include "./games/Obstacles_Tic_Tac_Toe.h"
#include "./games/sus.h"
#include "./games/four_in_a_row.h"
#include "./games/misere_TTT.h"
#include "./games/5x5_Tic_Tac_Toe.h"
#include "./games/4x4_Tic_Tac_Toe.h"
#include "./games/pyramid.h"
#include "./games/diamondTTT.h"
#include "./games/word_TTT.h"
#include <iostream>


int main() {
    while (true) {
        std::cout << "\n==============================\n"
            << "   FCAI Board Games Menu\n"
            << "==============================\n"
            << "1. SUS (3x3)\n"
            << "2. Four in a Row (6x7)\n" 
            << "3. 5x5 Tic-Tac-Toe (5x5)\n" 
            << "4. Word Tic-Tac-Toe (3x3)\n"
            << "5. Misere Tic-Tac-Toe (3x3)\n"
            << "6. Diamond Tic-Tac-Toe (5x5)\n"
            << "7. 4x4 Tic-Tac-Toe (4x4)\n"
            << "8. Pyramid Tic-Tac-Toe \n"
            << "9. Infinity X-O (3x3)\n"
            << "10. Numerical X-O (3x3)\n"
            << "11. Obstacle X-O (6x6) \n"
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
            auto ui = std::make_shared<SUSConsoleUI>();
            auto board = std::make_shared<SUSBoard>();
            auto players = ui->setup_players();
            bgf::GameEngine<char> game(board, players, ui);
            game.run();
            break;
        }
         case 2 : {
            auto ui = std::make_shared<FourInARowConsoleUI>();
            auto board = std::make_shared<FourInARowBoard>();
            auto players = ui->setup_players();
            bgf::GameEngine<char> game(board, players, ui);
            game.run();
            break;
        }
        case 3 : {
            auto ui = std::make_shared<XOConsoleUI5x5>();
            auto board = std::make_shared<XOBoard5x5>();
            auto players = ui->setup_players();
            bgf::GameEngine<char> game(board, players, ui);
            game.run();
            break;
        }
        case 4 : {
            auto ui = std::make_shared<WordConsoleUI>();
            auto board = std::make_shared<WordBoard>();
            auto players = ui->setup_players();
            bgf::GameEngine<char> game(board, players, ui);
            game.run();
            break;
        }
        case 5 : {
            auto ui = std::make_shared<MisereConsoleUI>();
            auto board = std::make_shared<MisereBoard>();
            auto players = ui->setup_players();
            bgf::GameEngine<char> game(board, players, ui);
            game.run();
            break;
        }
        case 6 : {
            auto ui = std::make_shared<DiamondConsoleUI>();
            auto board = std::make_shared<DiamondBoard>();
            auto players = ui->setup_players();
            bgf::GameEngine<char> game(board, players, ui);
            game.run();
            break;
        }
        case 7 : {
            auto ui = std::make_shared<XOConsoleUI4x4>();
            auto board = std::make_shared<XOBoard4x4>();
            auto players = ui->setup_players();
            bgf::GameEngine<char> game(board, players, ui);
            game.run();
            break;
        }
        case 8 : {
            auto ui = std::make_shared<PyramidConsoleUI>();
            auto board = std::make_shared<PyramidBoard>();
            auto players = ui->setup_players();
            bgf::GameEngine<char> game(board, players, ui);
            game.run();
            break;
        }
        case 9: {
            auto ui = std::make_shared<XOConsoleUIInfinity>();
            auto board = std::make_shared<XOBoardInfinity>();
            auto players = ui->setup_players();
            bgf::GameEngine<char> game(board, players, ui);
            game.run();
            break;
        }
       
        case 10: {
            auto ui = std::make_shared<XOConsoleUINumerical>();
            auto board = std::make_shared<XONumericalBoard>();
            auto players = ui->setup_players();
            bgf::GameEngine<int> game(board, players, ui);
            game.run();
            break;
        }
        case 11: {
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
