#include "Four_in_a_row.h"
#include <iostream>
#include <limits>

// ==================== FourInARowBoard ====================

// Bottoms keep track of the position of the top-most element
// in a column
FourInARowBoard::FourInARowBoard()
    : bgf::Board<char>(6, 7, BLANK), bottoms(7, 5) {
}

bool FourInARowBoard::bottom_most(int x, int y) {
	return bottoms[y] == x;
}

bool FourInARowBoard::update_board(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    char sym = move.get_symbol();

    if (!in_bounds(x, y) || board[x][y] != BLANK || !bottom_most(x, y)) {
        return false;
    }

    board[x][y] = sym;
    bottoms[y]-=1;
    ++n_moves;
    return true;
}

bool FourInARowBoard::undo_move(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();

    if (!in_bounds(x, y) || board[x][y] == BLANK) {
        return false;
    }

    board[x][y] = BLANK;
    --n_moves;
    return true;
}

bool FourInARowBoard::is_win(const bgf::Player<char>& player) const {
    char symb = player.get_symbol();
    const int win_w = 4;
    const int NRow = 6;
    const int NCol = 7;

    // Rows
    for (int i = 0; i < NRow; i++) {
        for (int j = 0; j <= NCol - win_w; j++) {
            int k = 0;
            while (k < win_w && board[i][j + k] == symb) k++;
            if (k == win_w) return true;
        }
    }

    // Columns
    for (int j = 0; j < NCol; j++) {
        for (int i = 0; i <= NRow - win_w; i++) {
            int k = 0;
            while (k < win_w && board[i + k][j] == symb) k++;
            if (k == win_w) return true;
        }
    }

    // Diagonals (down-right)
    for (int i = 0; i <= NRow - win_w; i++) {
        for (int j = 0; j <= NCol - win_w; j++) {
            int k = 0;
            while (k < win_w && board[i + k][j + k] == symb) k++;
            if (k == win_w) return true;
        }
    }

    // Anti-diagonals (up-right)
    for (int i = win_w - 1; i < NRow; i++) {
        for (int j = 0; j <= NCol - win_w; j++) {
            int k = 0;
            while (k < win_w && board[i - k][j + k] == symb) k++;
            if (k == win_w) return true;
        }
    }

    return false;
}

bool FourInARowBoard::is_draw(const bgf::Player<char>& player) const {
    return n_moves == 42 && !is_win(player);
}

std::unique_ptr<bgf::Board<char>> FourInARowBoard::clone() const {
    return std::make_unique<FourInARowBoard>(*this);
}

std::vector<bgf::Move<char>> FourInARowBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;
    moves.reserve(42 - n_moves);

    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < columns; ++j) {
            if (board[i][j] == BLANK) {
                moves.emplace_back(i, j, symbol);
            }
        }
    }
    return moves;
}

// ==================== FourInARowConsoleUI ====================

FourInARowConsoleUI::FourInARowConsoleUI()
    : bgf::ConsoleUI<char>(6) {
}

std::array<std::shared_ptr<bgf::Player<char>>, 2> FourInARowConsoleUI::setup_players() {
    auto create_player = [this](const std::string& label, char symbol) -> std::shared_ptr<bgf::Player<char>> {
        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);

        switch (type) {
        case bgf::PlayerType::RANDOM:
            return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);
        case bgf::PlayerType::AI:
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

std::optional<bgf::Move<char>> FourInARowConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int x, y;
    std::cout << "\n" << player.get_name() << " (" << player.get_symbol()
        << "), enter x (0 to 5) and y (0 to 6): ";

    while (!(std::cin >> x >> y) || x < 0 || x > 5 || y < 0 || y > 6) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input.";
    }

    return bgf::Move<char>(x, y, player.get_symbol());
}
