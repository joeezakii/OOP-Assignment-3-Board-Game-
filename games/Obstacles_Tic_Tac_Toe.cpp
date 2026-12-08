#include "Obstacles_Tic_Tac_Toe.h"
#include <random>
#include <vector>

Obs_board::Obs_board() : 
	Board<char>(6, 6, BLANK) {
}

bool Obs_board::update_board(const bgf::Move<char>& move) {
	int x = move.get_x();
	int y = move.get_y();
	char symb = move.get_symbol();

	if (!in_bounds(x, y) || board[x][y] != BLANK) {
		// invalid move
		return false;
	}

	// valid move
	
	// prefrom move
	board[x][y] = symb;
	++n_moves;

	// Random Obstacle
	std::random_device rd;
	std::mt19937 gen(rd());
	std::uniform_int_distribution<> dist(0, 5);

	int random_x = dist(gen);
	int random_y = dist(gen);
	
	while (board[random_x][random_y] != BLANK && n_moves < 36) {
		random_x = dist(gen);
		random_y = dist(gen);
	}
	board[random_x][random_y] = '#';
	return true;
}

bool Obs_board::undo_move(const bgf::Move<char>& move) {
	int x = move.get_x();
	int y = move.get_y();
	int symb = move.get_symbol();

	if (!in_bounds(x, y) || board[x][y] == BLANK) {
		return false;
	}

	board[x][y] = BLANK;
	--n_moves;
	return true;
}

// Not Final answer, think of a better way

bool Obs_board::is_win(const bgf::Player<char>& player) const {
    char symb = player.get_symbol();
    const int win_w = 4;
    const int N = 6;

    // Rows
    for (int i = 0; i < N; i++) {
        for (int j = 0; j <= N - win_w; j++) {
            int k = 0;
            while (k < win_w && board[i][j + k] == symb) k++;
            if (k == win_w) return true;
        }
    }

    // Columns
    for (int j = 0; j < N; j++) {
        for (int i = 0; i <= N - win_w; i++) {
            int k = 0;
            while (k < win_w && board[i + k][j] == symb) k++;
            if (k == win_w) return true;
        }
    }

    // Diagonals (down-right)
    for (int i = 0; i <= N - win_w; i++) {
        for (int j = 0; j <= N - win_w; j++) {
            int k = 0;
            while (k < win_w && board[i + k][j + k] == symb) k++;
            if (k == win_w) return true;
        }
    }

    // Anti-diagonals (up-right)
    for (int i = win_w - 1; i < N; i++) {
        for (int j = 0; j <= N - win_w; j++) {
            int k = 0;
            while (k < win_w && board[i - k][j + k] == symb) k++;
            if (k == win_w) return true;
        }
    }

    return false;
}

bool Obs_board::is_draw(const bgf::Player<char>& player) const {
	// 1 Move = 1 player move + 1 obstacle = 2
	return n_moves == 18 && !is_win(player);
}

std::vector<bgf::Move<char>> Obs_board::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;
    moves.reserve(36 - n_moves);

    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < columns; ++j) {
            if (board[i][j] == BLANK) {
                moves.emplace_back(i, j, symbol);
            }
        }
    }
    return moves;
}
// ==================== Obs_consoleUI ====================

Obs_console_UI::Obs_console_UI() : bgf::ConsoleUI<char>(6) {}

std::array<std::shared_ptr<bgf::Player<char>>, 2> Obs_console_UI::setup_players() {
    auto create_player = [this](const std::string& label, char symbol) -> std::shared_ptr<bgf::Player<char>> {
        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);

        switch (type) {
        case bgf::PlayerType::RANDOM:
            return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);
        case bgf::PlayerType::AI:
	    std::cout << "AI Player not implemented in this game" << std::endl;
        case bgf::PlayerType::HUMAN:
        default:
            return std::make_shared<bgf::Player<char>>(name, symbol, bgf::PlayerType::HUMAN);
        }
        };

    return {
        create_player("Player X", 'X'),
        create_player("Player O", 'O')
    };
}


std::optional<bgf::Move<char>> Obs_console_UI::get_human_move(const bgf::Player<char>& player) {
    int x, y;
    std::cout << "\n" << player.get_name() << " (" << player.get_symbol()
        << "), enter x and y (0 to 5): ";

    while (!(std::cin >> x >> y) || x < 0 || x > 5 || y < 0 || y > 5) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Please enter two numbers between 0 and 2: ";
    }

    return bgf::Move<char>(x, y, player.get_symbol());
}
