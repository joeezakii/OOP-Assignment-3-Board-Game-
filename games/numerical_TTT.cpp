#include "numerical_TTT.h"
#include <algorithm>
#include <iostream>
#include <limits>

// ==================== XONumericalBoard ====================

XONumericalBoard::XONumericalBoard()
    : bgf::Board<int>(3, 3, BLANK) { // change 6
}

// change 7: a number is "used" if it already appears somewhere on the board
bool XONumericalBoard::is_number_used(int number) const {
    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < columns; ++j) {
            if (board[i][j] == number) {
                return true;
            }
        }
    }
    return false;
}

bool XONumericalBoard::update_board(const bgf::Move<int>& move) {
    int x = move.get_x();
    int y = move.get_y();
    int sym = move.get_symbol();

    if (!in_bounds(x, y) || board[x][y] != BLANK) {
        return false;
    }

    // change 8: the placed number must be 1..9, unused, and of the right parity
    if (sym < 1 || sym > 9 || is_number_used(sym)) {
        return false;
    }
    bool odd_players_turn = (n_moves % 2 == 0); // change 8: even move count -> Player 1 (odd)
    bool number_is_odd = (sym % 2 == 1);        // change 8
    if (odd_players_turn != number_is_odd) {    // change 8
        return false;
    }

    board[x][y] = sym;
    ++n_moves;
    return true;
}

bool XONumericalBoard::undo_move(const bgf::Move<int>& move) { // change 6
    int x = move.get_x();
    int y = move.get_y();

    if (!in_bounds(x, y) || board[x][y] == BLANK) {
        return false;
    }

    board[x][y] = BLANK;
    --n_moves;
    return true;
}

// change 9: a line wins only if all three cells are filled AND they sum to 15
bool XONumericalBoard::is_winning_line(int a, int b, int c) const {
    return a != BLANK && b != BLANK && c != BLANK && (a + b + c == 15);
}

// change 9: the win no longer depends on whose numbers are in the line
bool XONumericalBoard::is_win(const bgf::Player<int>& /*player*/) const {
    for (int i = 0; i < 3; ++i) {
        if (is_winning_line(board[i][0], board[i][1], board[i][2]) ||   // change 9: row i
            is_winning_line(board[0][i], board[1][i], board[2][i])) {   // change 9: column i
            return true;
        }
    }

    return is_winning_line(board[0][0], board[1][1], board[2][2]) ||    // change 9: main diagonal
        is_winning_line(board[0][2], board[1][1], board[2][0]);         // change 9: anti-diagonal
}

bool XONumericalBoard::is_draw(const bgf::Player<int>& player) const { // change 6
    return n_moves == 9 && !is_win(player);
}

std::unique_ptr<bgf::Board<int>> XONumericalBoard::clone() const { // change 6
    return std::make_unique<XONumericalBoard>(*this);
}

std::vector<bgf::Move<int>> XONumericalBoard::get_valid_moves(int symbol) const { // change 6
    std::vector<bgf::Move<int>> moves; // change 6

    int first_number = (symbol % 2 == 1) ? 1 : 2; // change 10: odd player starts at 1, even player at 2

    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < columns; ++j) {
            if (board[i][j] == BLANK) {
                for (int number = first_number; number <= 9; number += 2) { // change 10: only this player's parity
                    if (!is_number_used(number)) {                          // change 10: skip used numbers
                        moves.emplace_back(i, j, number);                   // change 10: the move carries the NUMBER
                    }
                }
            }
        }
    }
    return moves;
}

// ==================== XOMinimaxPlayerNumerical ====================

XOMinimaxPlayerNumerical::XOMinimaxPlayerNumerical(std::string name, int symbol) // change 6
    : bgf::Player<int>(std::move(name), symbol, bgf::PlayerType::AI) { // change 6
}

int XOMinimaxPlayerNumerical::opponent_symbol() const { // change 6
    return (this->symbol == 1) ? 2 : 1; // change 11: tags are 1 (odd) and 2 (even)
}

int XOMinimaxPlayerNumerical::minimax(bgf::Board<int>& sim_board, int depth, bool is_maximizing) const { // change 6
    bgf::Player<int> self_probe(this->name, this->symbol, bgf::PlayerType::AI); // change 6

    // change 12: whoever moved LAST completed the 15-line.
    // If it is now the AI's turn (maximizing), the opponent just moved -> bad for the AI.
    if (sim_board.is_win(self_probe)) {
        return is_maximizing ? (depth - 10) : (10 - depth);
    }
    if (sim_board.is_draw(self_probe)) return 0;

    if (depth >= MAX_DEPTH) return 0; // change 13: stop looking further ahead (unknown = neutral)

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
 
std::optional<bgf::Move<int>> XOMinimaxPlayerNumerical::choose_move() { // change 6
    const bgf::Board<int>* board = this->get_board_ptr(); // change 6
    if (!board) return std::nullopt;

    std::unique_ptr<bgf::Board<int>> sim_board = board->clone(); // change 6
    if (!sim_board) return std::nullopt;

    std::vector<bgf::Move<int>> candidates = sim_board->get_valid_moves(this->symbol); // change 6
    if (candidates.empty()) return std::nullopt;

    int best_score = std::numeric_limits<int>::min();
    std::optional<bgf::Move<int>> best_move = std::nullopt; // change 6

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

// ==================== XOConsoleUINumerical ====================

XOConsoleUINumerical::XOConsoleUINumerical()
    : bgf::ConsoleUI<int>(3) { // change 6
}

std::array<std::shared_ptr<bgf::Player<int>>, 2> XOConsoleUINumerical::setup_players() { // change 6
    auto create_player = [this](const std::string& label, int symbol) -> std::shared_ptr<bgf::Player<int>> { // change 6
        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);

        switch (type) {
        case bgf::PlayerType::RANDOM:
            return std::make_shared<bgf::RandomPlayer<int>>(name, symbol); // change 6
        case bgf::PlayerType::AI:
            return std::make_shared<XOMinimaxPlayerNumerical>(name, symbol);
        case bgf::PlayerType::HUMAN:
        default:
            return std::make_shared<bgf::Player<int>>(name, symbol, bgf::PlayerType::HUMAN); // change 6
        }
        };

    return {
        create_player("Player 1 (odd numbers)", 1),  // change 14: tag 1 = odd player, must be first
        create_player("Player 2 (even numbers)", 2)  // change 14: tag 2 = even player
    };
}

std::optional<bgf::Move<int>> XOConsoleUINumerical::get_human_move(const bgf::Player<int>& player) {
    int x, y, number; // change 15: the human also chooses which number to place
    bool wants_odd = (player.get_symbol() % 2 == 1); // change 15

    // change 15: show which numbers are still available to this player
    std::cout << "\n" << player.get_name() << " (" << (wants_odd ? "odd" : "even") << "), available numbers:";
    const bgf::Board<int>* board = player.get_board_ptr();
    for (int n = (wants_odd ? 1 : 2); n <= 9; n += 2) {
        bool used = false;
        if (board) {
            for (int i = 0; i < board->get_rows(); ++i)
                for (int j = 0; j < board->get_columns(); ++j)
                    if (board->get_cell(i, j) == n) used = true;
        }
        if (!used) std::cout << " " << n;
    }
    std::cout << "\nEnter x, y (0 to 2) and a number: "; // change 15

    while (!(std::cin >> x >> y >> number) || x < 0 || x > 2 || y < 0 || y > 2 || // change 15
           number < 1 || number > 9 || (number % 2 == 1) != wants_odd) {          // change 15
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Enter x y (0 to 2) and an "                   // change 15
                  << (wants_odd ? "odd" : "even") << " number (1 to 9): ";
    }

    return bgf::Move<int>(x, y, number); // change 15: the move carries the chosen NUMBER, not the player tag
}
