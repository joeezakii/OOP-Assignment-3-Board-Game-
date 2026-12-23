#include "lib/BoardGame_Framework.h"
#include "lib/XO_Game.h"
#include "games/Obstacles_Tic_Tac_Toe.h"
#include "games/numerical_TTT.h"
#include "games/sus.h"
#include "games/Four_in_a_row.h"
#include "games/Misere_TTT.h"
#include "games/pyramidTTT.h"
#include "games/4x4_Tic_Tac_Toe.h"
#include "games/word_TTT.h"
#include "games/diamondTTT.h"
#include "games/5x5_Tic_Tac_Toe.h"
#include "games/infinityTTT.h"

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

void play_4_4() {
	auto ui = std::make_shared<XOConsoleUI4x4>();
	auto board = std::make_shared<XOBoard4x4>();
	auto players = ui->setup_players();

	bgf::GameEngine<char> game(board, players, ui);
	game.run();
}
void play_word() {
	auto ui = std::make_shared<WordConsoleUI>();
	auto board = std::make_shared<WordBoard>();
	auto players = ui->setup_players();

	bgf::GameEngine<char> game(board, players, ui);
	game.run();
}

void play_diamond() {
	auto ui = std::make_shared<DiamondConsoleUI>();
	auto board = std::make_shared<DiamondBoard>();
	auto players = ui->setup_players();

	bgf::GameEngine<char> game(board, players, ui);
	game.run();
}

void play_infinity() {
	auto ui = std::make_shared<XOConsoleUIInfinity>();
	auto board = std::make_shared<XOBoardInfinity>();
	auto players = ui->setup_players();

	bgf::GameEngine<char> game(board, players, ui);
	game.run();
}

void play_5_5() {
	auto ui = std::make_shared<XOConsoleUI5x5>();
	auto board = std::make_shared<XOBoard5x5>();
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
            << "8. Diamond X-O (6x6)\n"
            << "9. 4x4 X-O (4x4)\n"
            << "10. 5x5 X-O (5x5)\n"
            << "11. Word X-O (3x3)\n"
            << "12. infinity X-O (6x6)\n"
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
        case 8:
            play_diamond();
            break;
        case 9:
            play_4_4();
            break;
        case 10:
            play_5_5();
            break;
        case 11:
            play_word();
            break;
	case 12:
	    play_infinity();
	    break;
        default:
            std::cout << "Invalid choice. Try again.\n";
            break;
        }
    }
    return 0;
}
