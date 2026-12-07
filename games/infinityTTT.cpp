#include "infinityTTT.h"
#include <algorithm>
#include <iostream>
#include <limits>

// ==================== XOBoardInfinity ====================

XOBoardInfinity::XOBoardInfinity()
    : bgf::Board<char>(3, 3, BLANK) {
}

bool XOBoardInfinity::update_board(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    char sym = move.get_symbol();

    if (!in_bounds(x, y) || board[x][y] != BLANK) {
        return false;
    }

    board[x][y] = sym;
    ++n_moves;
    move_log.push_back(move);
    if (move_log.size() > 6) {                                    // change 2: keep full history; clear oldest active mark on board
        const auto& oldest = move_log[move_log.size() - 7];       // change 2: turn 7 -> index 0, turn 8 -> index 1, ...
        board[oldest.get_x()][oldest.get_y()] = BLANK;            // change 2: vanish from the 3x3 grid
    }
    return true;
}

bool XOBoardInfinity::undo_move(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();

    if (!in_bounds(x, y) || board[x][y] == BLANK ||               // change 3: ensure move matches the latest logged move
        move_log.empty() || move_log.back().get_x() != x || move_log.back().get_y() != y) { // change 3
        return false;
    }

    if (move_log.size() > 6) {                                    // change 3: bring back the mark that vanished on this turn
        const auto& restored = move_log[move_log.size() - 7];     // change 3
        board[restored.get_x()][restored.get_y()] = restored.get_symbol(); // change 3
    }

    board[x][y] = BLANK;                                          // change 3: remove the undone move and pop from log
    move_log.pop_back();                                          // change 3
    --n_moves;                                                    // change 3
    return true;
}

bool XOBoardInfinity::is_win(const bgf::Player<char>& player) const {
    char s = player.get_symbol();

    for (int i = 0; i < 3; ++i) {
        if ((board[i][0] == s && board[i][1] == s && board[i][2] == s) ||
            (board[0][i] == s && board[1][i] == s && board[2][i] == s)) {
            return true;
        }
    }

    return (board[0][0] == s && board[1][1] == s && board[2][2] == s) ||
        (board[0][2] == s && board[1][1] == s && board[2][0] == s);
}

bool XOBoardInfinity::is_draw(const bgf::Player<char>& /*player*/) const {
    return false; // In Infinity Tic-Tac-Toe, the game cannot end in a draw as when the symbols entered are greater than 6, the game will remove the oldest move
}

std::unique_ptr<bgf::Board<char>> XOBoardInfinity::clone() const {
    return std::make_unique<XOBoardInfinity>(*this);
}

std::vector<bgf::Move<char>> XOBoardInfinity::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;

    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < columns; ++j) {
            if (board[i][j] == BLANK) {
                moves.emplace_back(i, j, symbol);
            }
        }
    }
    return moves;
}

// ==================== XOMinimaxPlayerInfinity ====================

XOMinimaxPlayerInfinity::XOMinimaxPlayerInfinity(std::string name, char symbol)
    : bgf::Player<char>(std::move(name), symbol, bgf::PlayerType::AI) {
}

char XOMinimaxPlayerInfinity::opponent_symbol() const {
    return (this->symbol == 'X') ? 'O' : 'X';
}

int XOMinimaxPlayerInfinity::minimax(bgf::Board<char>& sim_board, int depth, bool is_maximizing) const {
    bgf::Player<char> self_probe(this->name, this->symbol, bgf::PlayerType::AI);
    bgf::Player<char> opp_probe("Opponent", opponent_symbol(), bgf::PlayerType::HUMAN);

    if (sim_board.is_win(self_probe)) return 10 - depth;
    if (sim_board.is_win(opp_probe)) return depth - 10;
    if (sim_board.is_draw(self_probe)) return 0;
    if (depth >= MAX_DEPTH) return 0; // change 4: stop recursion so infinite games don't stack-overflow

    if (is_maximizing) {
        int best_score = std::numeric_limits<int>::min();
        for (const auto& move : sim_board.get_valid_moves(this->symbol)) {
            sim_board.update_board(move);
            best_score = std::max(best_score, minimax(sim_board, depth + 1, false));
            sim_board.undo_move(move);
        }
        return best_score;
    }
    else {
        int best_score = std::numeric_limits<int>::max();
        for (const auto& move : sim_board.get_valid_moves(opponent_symbol())) {
            sim_board.update_board(move);
            best_score = std::min(best_score, minimax(sim_board, depth + 1, true));
            sim_board.undo_move(move);
        }
        return best_score;
    }
}
 
std::optional<bgf::Move<char>> XOMinimaxPlayerInfinity::choose_move() {
    const bgf::Board<char>* board = this->get_board_ptr();
    if (!board) return std::nullopt;

    std::unique_ptr<bgf::Board<char>> sim_board = board->clone();
    if (!sim_board) return std::nullopt;

    std::vector<bgf::Move<char>> candidates = sim_board->get_valid_moves(this->symbol);
    if (candidates.empty()) return std::nullopt;

    int best_score = std::numeric_limits<int>::min();
    std::optional<bgf::Move<char>> best_move = std::nullopt;

    for (const auto& move : candidates) {
        sim_board->update_board(move);
        int score = minimax(*sim_board, 0, false);
        sim_board->undo_move(move);

        if (score > best_score) {
            best_score = score;
            best_move = move;
        }
    }

    return best_move;
}

// ==================== XOConsoleUIInfinity ====================

XOConsoleUIInfinity::XOConsoleUIInfinity() // change 5: rename UI class to avoid linker collision with XO_Game.cpp
    : bgf::ConsoleUI<char>(3) {
}

std::array<std::shared_ptr<bgf::Player<char>>, 2> XOConsoleUIInfinity::setup_players() { // change 5
    auto create_player = [this](const std::string& label, char symbol) -> std::shared_ptr<bgf::Player<char>> {
        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);

        switch (type) {
        case bgf::PlayerType::RANDOM:
            return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);
        case bgf::PlayerType::AI:
            return std::make_shared<XOMinimaxPlayerInfinity>(name, symbol);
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

std::optional<bgf::Move<char>> XOConsoleUIInfinity::get_human_move(const bgf::Player<char>& player) { // change 5
    int x, y;
    std::cout << "\n" << player.get_name() << " (" << player.get_symbol()
        << "), enter x and y (0 to 2): ";

    while (!(std::cin >> x >> y) || x < 0 || x > 2 || y < 0 || y > 2) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Please enter two numbers between 0 and 2: ";
    }

    return bgf::Move<char>(x, y, player.get_symbol());
}
