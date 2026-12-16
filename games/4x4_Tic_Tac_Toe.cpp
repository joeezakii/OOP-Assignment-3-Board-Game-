#include "4x4_Tic_Tac_Toe.h"
#include <algorithm>
#include <cmath> // change 3: needed for std::abs when checking 1-step adjacency
#include <iostream>
#include <limits>

// ==================== XOBoard4x4 ====================

XOBoard4x4::XOBoard4x4()
    : bgf::Board<char>(4, 4, BLANK) {
    board[0][0] = 'O';
    board[0][1] = 'X';
    board[0][2] = 'O';
    board[0][3] = 'X';

    board[3][0] = 'X';
    board[3][1] = 'O';
    board[3][2] = 'X';
    board[3][3] = 'O';
}

bool XOBoard4x4::update_board(const bgf::Move<char>& move) {
    if (!move.has_origin()) { // change 4: every 4x4 move must slide an existing token from (from_x, from_y)
        return false;
    }

    int from_x = *move.get_from_x(); // change 4
    int from_y = *move.get_from_y(); // change 4
    int x = move.get_x();
    int y = move.get_y();
    char sym = move.get_symbol();

    // change 4: check bounds, player owns the source token, target square is empty, and step is 1 square orthogonally
    if (!in_bounds(from_x, from_y) || !in_bounds(x, y)) {
        return false;
    }
    if (board[from_x][from_y] != sym || board[x][y] != BLANK) {
        return false;
    }
    if (std::abs(x - from_x) + std::abs(y - from_y) != 1) { // change 4: forbids diagonals and jumping
        return false;
    }

    board[from_x][from_y] = BLANK; // change 4: vacate old square
    board[x][y] = sym;             // change 4: occupy adjacent square
    ++n_moves;
    return true;
}

bool XOBoard4x4::undo_move(const bgf::Move<char>& move) {
    if (!move.has_origin()) { // change 5: reverse the token slide for minimax backtracking
        return false;
    }

    int from_x = *move.get_from_x(); // change 5
    int from_y = *move.get_from_y(); // change 5
    int x = move.get_x();
    int y = move.get_y();
    char sym = move.get_symbol();

    if (!in_bounds(from_x, from_y) || !in_bounds(x, y) ||
        board[x][y] != sym || board[from_x][from_y] != BLANK) { // change 5
        return false;
    }

    board[x][y] = BLANK;           // change 5: clear destination
    board[from_x][from_y] = sym;   // change 5: restore token to origin
    --n_moves;
    return true;
}

static int count_three_in_a_row(const bgf::Board<char>& b, char s) {
    int count = 0;
    // Horizontal and vertical 3-in-a-row windows
    for (int i = 0; i < 4; ++i) {
        for (int j = 0; j <= 1; ++j) { // change 6: on a 4x4 grid (0..3), a 3-cell window starts at 0 or 1 (not 2!)
            if (b.get_cell(i, j) == s && b.get_cell(i, j + 1) == s && b.get_cell(i, j + 2) == s)
                ++count;
            if (b.get_cell(j, i) == s && b.get_cell(j + 1, i) == s && b.get_cell(j + 2, i) == s)
                ++count;
        }
    }
    // Both diagonal directions (down-right and down-left)
    for (int i = 0; i <= 1; ++i) {     // change 6: 0..1 prevents reading index 4 out of bounds
        for (int j = 0; j <= 1; ++j) { // change 6
            if (b.get_cell(i, j) == s && b.get_cell(i + 1, j + 1) == s && b.get_cell(i + 2, j + 2) == s)
                ++count;
            if (b.get_cell(i, j + 2) == s && b.get_cell(i + 1, j + 1) == s && b.get_cell(i + 2, j) == s)
                ++count;
        }
    }
    return count;
}

bool XOBoard4x4::is_win(const bgf::Player<char>& player) const {
    // change 7: first player to align 3 tokens in any row, column, or diagonal wins immediately
    return count_three_in_a_row(*this, player.get_symbol()) > 0;
}

bool XOBoard4x4::is_draw(const bgf::Player<char>& /*player*/) const {
    // change 8: tokens slide without adding new pieces, so the board never fills up
    return false;
}

std::unique_ptr<bgf::Board<char>> XOBoard4x4::clone() const {
    return std::make_unique<XOBoard4x4>(*this);
}

std::vector<bgf::Move<char>> XOBoard4x4::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves; // change 9: removed reserve(16 - n_moves) since n_moves can exceed 16
    constexpr int dx[4] = {-1, 1, 0, 0}; // change 9: up, down, left, right
    constexpr int dy[4] = {0, 0, -1, 1}; // change 9

    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < columns; ++j) {
            if (board[i][j] == symbol) { // change 9: find each of this player's 4 tokens
                for (int d = 0; d < 4; ++d) {
                    int ni = i + dx[d];
                    int nj = j + dy[d];
                    if (in_bounds(ni, nj) && board[ni][nj] == BLANK) {
                        moves.emplace_back(ni, nj, symbol, i, j); // change 9: Move(to_x, to_y, sym, from_x, from_y)
                    }
                }
            }
        }
    }
    return moves;
}

// implementation of smart ai on 4x4_ttt

// change 10: count open 2-in-a-row windows (two of 's' + one BLANK) to guide minimax when MAX_DEPTH is reached
static int count_open_twos(const bgf::Board<char>& b, char s) {
    auto is_open_two = [](char c1, char c2, char c3, char sym) {
        int sc = (c1 == sym) + (c2 == sym) + (c3 == sym);
        int bc = (c1 == ' ') + (c2 == ' ') + (c3 == ' ');
        return sc == 2 && bc == 1;
    };

    int count = 0;
    for (int i = 0; i < 4; ++i) {
        for (int j = 0; j <= 1; ++j) {
            if (is_open_two(b.get_cell(i, j), b.get_cell(i, j + 1), b.get_cell(i, j + 2), s)) ++count;
            if (is_open_two(b.get_cell(j, i), b.get_cell(j + 1, i), b.get_cell(j + 2, i), s)) ++count;
        }
    }
    for (int i = 0; i <= 1; ++i) {
        for (int j = 0; j <= 1; ++j) {
            if (is_open_two(b.get_cell(i, j), b.get_cell(i + 1, j + 1), b.get_cell(i + 2, j + 2), s)) ++count;
            if (is_open_two(b.get_cell(i, j + 2), b.get_cell(i + 1, j + 1), b.get_cell(i + 2, j), s)) ++count;
        }
    }
    return count;
}

XOMinimaxPlayer4x4::XOMinimaxPlayer4x4(std::string name, char symbol)
    : bgf::Player<char>(std::move(name), symbol, bgf::PlayerType::AI) {
}

char XOMinimaxPlayer4x4::opponent_symbol() const {
    return (this->symbol == 'X') ? 'O' : 'X';
}

int XOMinimaxPlayer4x4::minimax(bgf::Board<char>& sim_board, int depth, bool is_maximizing) const {
    bgf::Player<char> self_probe(this->name, this->symbol, bgf::PlayerType::AI);
    bgf::Player<char> opp_probe("Opponent", opponent_symbol(), bgf::PlayerType::HUMAN);

    if (sim_board.is_win(self_probe)) return 100 - depth;
    if (sim_board.is_win(opp_probe)) return depth - 100;
    if (sim_board.is_draw(self_probe)) return 0;

    if (depth >= MAX_DEPTH) {
        // change 10: at cutoff no 3-in-a-row exists yet, so score open 2-in-a-row threats instead
        return count_open_twos(sim_board, this->symbol)
             - count_open_twos(sim_board, opponent_symbol());
    }

    if (is_maximizing) {
        auto moves = sim_board.get_valid_moves(this->symbol);
        if (moves.empty()) return 0; // change 10: guard if all tokens are blocked
        int best_score = std::numeric_limits<int>::min();
        for (const auto& move : moves) {
            sim_board.update_board(move);
            best_score = std::max(best_score, minimax(sim_board, depth + 1, false));
            sim_board.undo_move(move);
        }
        return best_score;
    }
    else {
        auto moves = sim_board.get_valid_moves(opponent_symbol());
        if (moves.empty()) return 0; // change 10
        int best_score = std::numeric_limits<int>::max();
        for (const auto& move : moves) {
            sim_board.update_board(move);
            best_score = std::min(best_score, minimax(sim_board, depth + 1, true));
            sim_board.undo_move(move);
        }
        return best_score;
    }
}
 
std::optional<bgf::Move<char>> XOMinimaxPlayer4x4::choose_move() {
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

// ==================== XOConsoleUI4x4 ====================

XOConsoleUI4x4::XOConsoleUI4x4()
    : bgf::ConsoleUI<char>(4) {
}

std::array<std::shared_ptr<bgf::Player<char>>, 2> XOConsoleUI4x4::setup_players() {
    auto create_player = [this](const std::string& label, char symbol) -> std::shared_ptr<bgf::Player<char>> {
        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);

        switch (type) {
        case bgf::PlayerType::RANDOM:
            return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);
        case bgf::PlayerType::AI:
            return std::make_shared<XOMinimaxPlayer4x4>(name, symbol);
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

std::optional<bgf::Move<char>> XOConsoleUI4x4::get_human_move(const bgf::Player<char>& player) {
    int from_x, from_y, to_x, to_y; // change 11: read source token position and destination position
    std::cout << "\n" << player.get_name() << " (" << player.get_symbol()
        << "), enter from_x from_y and to_x to_y (0 to 3): "; // change 11

    while (!(std::cin >> from_x >> from_y >> to_x >> to_y) || // change 11
           from_x < 0 || from_x > 3 || from_y < 0 || from_y > 3 ||
           to_x < 0 || to_x > 3 || to_y < 0 || to_y > 3) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Enter four numbers (from_x from_y to_x to_y) between 0 and 3: "; // change 11
    }

    return bgf::Move<char>(to_x, to_y, player.get_symbol(), from_x, from_y); // change 11
}
