#include "5x5_Tic_Tac_Toe.h"
#include <algorithm>
#include <iostream>
#include <limits>

// ==================== XOBoard5x5 ====================

XOBoard5x5::XOBoard5x5()
    : bgf::Board<char>(5, 5, BLANK) {
}

bool XOBoard5x5::update_board(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    char sym = move.get_symbol();

    if (!in_bounds(x, y) || board[x][y] != BLANK) {
        return false;
    }

    board[x][y] = sym;
    ++n_moves;
    return true;
}

bool XOBoard5x5::undo_move(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();

    if (!in_bounds(x, y) || board[x][y] == BLANK) {
        return false;
    }

    board[x][y] = BLANK;
    --n_moves;
    return true;
}
static int count_three_in_a_row(const bgf::Board<char>& b, char s) {
    int count = 0;
    // Horizontal and vertical 3-in-a-row windows
    for (int i = 0; i < 5; ++i) {
        for (int j = 0; j <= 2; ++j) {
            if (b.get_cell(i, j) == s && b.get_cell(i, j + 1) == s && b.get_cell(i, j + 2) == s)
                ++count;
            if (b.get_cell(j, i) == s && b.get_cell(j + 1, i) == s && b.get_cell(j + 2, i) == s)
                ++count;
        }
    }
    // Both diagonal directions (down-right and down-left)
    for (int i = 0; i <= 2; ++i) {
        for (int j = 0; j <= 2; ++j) {
            if (b.get_cell(i, j) == s && b.get_cell(i + 1, j + 1) == s && b.get_cell(i + 2, j + 2) == s)
                ++count;
            if (b.get_cell(i, j + 2) == s && b.get_cell(i + 1, j + 1) == s && b.get_cell(i + 2, j) == s)
                ++count;
        }
    }
    return count;
}

bool XOBoard5x5::is_win(const bgf::Player<char>& player) const {
    char s = player.get_symbol();
    char opponent = (s == 'X') ? 'O' : 'X';


    return (n_moves == 24 && count_three_in_a_row(*this, s) > count_three_in_a_row(*this, opponent));
}

bool XOBoard5x5::is_draw(const bgf::Player<char>& player) const {
    return n_moves == 24 && !is_win(player) && !is_lose(player);
}

bool XOBoard5x5::is_lose(const bgf::Player<char>& player) const {
     char s = player.get_symbol();
    char opponent = (s == 'X') ? 'O' : 'X';

    

    return (n_moves == 24 && count_three_in_a_row(*this, opponent) > count_three_in_a_row(*this, s));
}


std::unique_ptr<bgf::Board<char>> XOBoard5x5::clone() const {
    return std::make_unique<XOBoard5x5>(*this);
}

std::vector<bgf::Move<char>> XOBoard5x5::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;
    moves.reserve(25 - n_moves);

    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < columns; ++j) {
            if (board[i][j] == BLANK) {
                moves.emplace_back(i, j, symbol);
            }
        }
    }
    return moves;
}

// implementation of smart ai on 5x5_ttt


XOMinimaxPlayer5x5::XOMinimaxPlayer5x5(std::string name, char symbol)
    : bgf::Player<char>(std::move(name), symbol, bgf::PlayerType::AI) {
}

char XOMinimaxPlayer5x5::opponent_symbol() const {
    return (this->symbol == 'X') ? 'O' : 'X';
}

int XOMinimaxPlayer5x5::minimax(bgf::Board<char>& sim_board, int depth, bool is_maximizing) const {
    bgf::Player<char> self_probe(this->name, this->symbol, bgf::PlayerType::AI);
    bgf::Player<char> opp_probe("Opponent", opponent_symbol(), bgf::PlayerType::HUMAN);

    if (sim_board.is_win(self_probe)) return 100 - depth;
    if (sim_board.is_win(opp_probe)) return depth - 100;
    if (sim_board.is_draw(self_probe)) return 0;

    if (depth >= MAX_DEPTH) {
        return count_three_in_a_row(sim_board, this->symbol)
             - count_three_in_a_row(sim_board, opponent_symbol());
    }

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
 
std::optional<bgf::Move<char>> XOMinimaxPlayer5x5::choose_move() {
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

// ==================== XOConsoleUI ====================

XOConsoleUI5x5::XOConsoleUI5x5()
    : bgf::ConsoleUI<char>(5) {
}

std::array<std::shared_ptr<bgf::Player<char>>, 2> XOConsoleUI5x5::setup_players() {
    auto create_player = [this](const std::string& label, char symbol) -> std::shared_ptr<bgf::Player<char>> {
        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);

        switch (type) {
        case bgf::PlayerType::RANDOM:
            return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);
        case bgf::PlayerType::AI:
            return std::make_shared<XOMinimaxPlayer5x5>(name, symbol);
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

std::optional<bgf::Move<char>> XOConsoleUI5x5::get_human_move(const bgf::Player<char>& player) {
    int x, y;
    std::cout << "\n" << player.get_name() << " (" << player.get_symbol()
        << "), enter x and y (0 to 4): ";

    while (!(std::cin >> x >> y) || x < 0 || x > 4 || y < 0 || y > 4) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Please enter two numbers between 0 and 4: ";
    }

    return bgf::Move<char>(x, y, player.get_symbol());
}