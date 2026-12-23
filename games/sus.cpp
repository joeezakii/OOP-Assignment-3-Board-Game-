#include "sus.h"
#include <algorithm>
#include <iostream>
#include <limits>

// ==================== XOBoard ====================

SUSBoard::SUSBoard()
    : bgf::Board<char>(3, 3, BLANK) {
}

bool SUSBoard::update_board(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    char sym = move.get_symbol();

    if (!in_bounds(x, y) || board[x][y] != BLANK) {
        return false;
    }

    int before = count_sus(); // count sus before the move
    board[x][y] = sym;
    ++n_moves;
    int gained = count_sus() - before; // count sus afetr
				       // the difference is the gained points

    if (sym == 'S') {
	points_S += gained;
    } else {
	points_U += gained;
    }
    return true;
}

bool SUSBoard::undo_move(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();

    if (!in_bounds(x, y) || board[x][y] == BLANK) {
        return false;
    }

    board[x][y] = BLANK;
    --n_moves;
    return true;
}


// player S makes the last move, so you have to check
// whether S wins

bool SUSBoard::is_win(const bgf::Player<char>& player) const {
    return n_moves == 9 && points_S > points_U;
}

// or whether S loses

bool SUSBoard::is_lose(const bgf::Player<char>& player) const {
    return n_moves == 9 && points_S < points_U;
}

bool SUSBoard::is_draw(const bgf::Player<char>& player) const {
    return n_moves == 9 && points_S == points_U;
}

int SUSBoard::count_sus() const {
    auto sus = [](char a, char b, char c) {
        return a == 'S' && b == 'U' && c == 'S';
    };
    int count = 0;
    for (int i = 0; i < 3; ++i) {
        count += sus(board[i][0], board[i][1], board[i][2]);  // row
        count += sus(board[0][i], board[1][i], board[2][i]);  // column
    }
    count += sus(board[0][0], board[1][1], board[2][2]);      // diagonals
    count += sus(board[0][2], board[1][1], board[2][0]);
    return count;
}

std::unique_ptr<bgf::Board<char>> SUSBoard::clone() const {
    return std::make_unique<SUSBoard>(*this);
}

std::vector<bgf::Move<char>> SUSBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;
    // Pre allocating memory for remaining moves
    moves.reserve(9 - n_moves);

    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < columns; ++j) {
            if (board[i][j] == BLANK) {
		    // Better version of push_back
		    // Takes the raw constructor arguments (i, j, symbol) and forwards them directly to bgf::Move<char>'s constructor inside the vector's pre-allocated memory slot.
                moves.emplace_back(i, j, symbol);
            }
        }
    }
    return moves;
}

// implementation of smart ai on sus
XOMinimaxPlayerSUS::XOMinimaxPlayerSUS(std::string name, char symbol)
    : bgf::Player<char>(std::move(name), symbol, bgf::PlayerType::AI) {
}

char XOMinimaxPlayerSUS::opponent_symbol() const {
    return (this->symbol == 'S') ? 'U' : 'S';
}

int XOMinimaxPlayerSUS::minimax(bgf::Board<char>& sim_board, int depth, bool is_maximizing) const {
    bgf::Player<char> self_probe(this->name, this->symbol, bgf::PlayerType::AI);
    bgf::Player<char> opp_probe("Opponent", opponent_symbol(), bgf::PlayerType::HUMAN);

    if (sim_board.is_win(self_probe)) return 10 - depth;
    if (sim_board.is_win(opp_probe)) return depth - 10;
    if (sim_board.is_draw(self_probe)) return 0;
    if (depth >= MAX_DEPTH) return 0;

    if (is_maximizing) {
        auto moves = sim_board.get_valid_moves(this->symbol);
        if (moves.empty()) return 0;
        int best_score = std::numeric_limits<int>::min();
        for (const auto& move : moves) {
            std::unique_ptr<bgf::Board<char>> next_board = sim_board.clone();
            next_board->update_board(move);
            best_score = std::max(best_score, minimax(*next_board, depth + 1, false));
        }
        return best_score;
    }
    else {
        auto moves = sim_board.get_valid_moves(opponent_symbol());
        if (moves.empty()) return 0;
        int best_score = std::numeric_limits<int>::max();
        for (const auto& move : moves) {
            std::unique_ptr<bgf::Board<char>> next_board = sim_board.clone();
            next_board->update_board(move);
            best_score = std::min(best_score, minimax(*next_board, depth + 1, true));
        }
        return best_score;
    }
}

std::optional<bgf::Move<char>> XOMinimaxPlayerSUS::choose_move() {
    const bgf::Board<char>* board = this->get_board_ptr();
    if (!board) return std::nullopt;

    std::vector<bgf::Move<char>> candidates = board->get_valid_moves(this->symbol);
    if (candidates.empty()) return std::nullopt;

    int best_score = std::numeric_limits<int>::min();
    std::optional<bgf::Move<char>> best_move = std::nullopt;

    for (const auto& move : candidates) {
        std::unique_ptr<bgf::Board<char>> sim_board = board->clone();
        if (!sim_board) return std::nullopt;
        sim_board->update_board(move);
        int score = minimax(*sim_board, 0, false);

        if (score > best_score) {
            best_score = score;
            best_move = move;
        }
    }

    return best_move;
}

// ==================== XOConsoleUI ====================

SUSConsoleUI::SUSConsoleUI()
    : bgf::ConsoleUI<char>(3) {
}

std::array<std::shared_ptr<bgf::Player<char>>, 2> SUSConsoleUI::setup_players() {
	// [this] lets it call the UI's member functions.
    auto create_player = [this](const std::string& label, char symbol) -> std::shared_ptr<bgf::Player<char>> {
        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);

        switch (type) {
        case bgf::PlayerType::RANDOM:
            return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);
        case bgf::PlayerType::AI:
            // implementation of smart ai on sus
            return std::make_shared<XOMinimaxPlayerSUS>(name, symbol);
        case bgf::PlayerType::HUMAN:
        default:
            return std::make_shared<bgf::Player<char>>(name, symbol, bgf::PlayerType::HUMAN);
        }
        };

    return {
        create_player("Player S", 'S'),
        create_player("Player U", 'U')
    };
}

std::optional<bgf::Move<char>> SUSConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int x, y;
    std::cout << "\n" << player.get_name() << " (" << player.get_symbol()
        << "), enter S and U (0 to 2): ";

    while (!(std::cin >> x >> y) || x < 0 || x > 2 || y < 0 || y > 2) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Please enter two numbers between 0 and 2: ";
    }

    return bgf::Move<char>(x, y, player.get_symbol());
}