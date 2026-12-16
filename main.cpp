#include "lib/BoardGame_Framework.h"
#include "lib/XO_Game.h"
#include "games/Obstacles_Tic_Tac_Toe.h"
#include "games/numerical_TTT.h"
#include "games/sus.h"
#include "games/Four_in_a_row.h"
#include "games/Misere_TTT.h"
#include "games/pyramidTTT.h"

void play_xo() {
    auto ui = std::make_shared<XOConsoleUI>();
    auto board = std::make_shared<XOBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void play_obs() {
	auto ui = std::make_shared<Obs_console_UI>();
	auto board = std::make_shared<Obs_board>();
	auto players = ui->setup_players();

	bgf::GameEngine<char> game(board, players, ui);
	game.run();
}

void play_numerical() {
   auto ui = std::make_shared<XOConsoleUINumerical>();
   auto board = std::make_shared<XONumericalBoard>();
   auto players = ui->setup_players();
  
   bgf::GameEngine<int> game(board, players, ui);
   game.run();
}

void play_sus() {
   auto ui = std::make_shared<SUSConsoleUI>();
   auto board = std::make_shared<SUSBoard>();
   auto players = ui->setup_players();
  
   bgf::GameEngine<char> game(board, players, ui);
   game.run();
}

void play_four_in_a_row() {
   auto ui = std::make_shared<FourInARowConsoleUI >();
   auto board = std::make_shared<FourInARowBoard>();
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

void play_pyramid() {
	auto ui = std::make_shared<PyramidConsoleUI>();
	auto board = std::make_shared<PyramidBoard>();
	auto players = ui->setup_players();

	bgf::GameEngine<char> game(board, players, ui);
	game.run();
}

int main() {
    while (true) {
        std::cout << "\n==============================\n"
            << "   FCAI Board Games Menu\n"
            << "==============================\n"
            << "1. Classic X-O (3x3)\n"
            << "2. Numerical X-O (3x3)\n"
            << "3. Obstacles X-O (6x6)\n"
            << "4. SUS X-O (6x6)\n"
            << "5. Misere X-O (6x6)\n"
            << "6. Four_in_a_Row X-O (6x6)\n"
            << "7. Pyramid X-O (6x6)\n"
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
        case 1:
            play_xo();
            break;
        case 2:
	    play_numerical();
            break;
        case 3:
            play_obs();
            break;
        case 4:
            play_sus();
            break;
        case 5:
            play_misere();
            break;
        case 6:
            play_four_in_a_row();
            break;
        case 7:
            play_pyramid();
            break;
        default:
            std::cout << "Invalid choice. Try again.\n";
            break;
        }
    }
    return 0;
}
