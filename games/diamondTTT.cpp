#include "diamondTTT.h"
#include <iostream>
#include <algorithm>
#include <limits>

// ==================== DiamondBoard ====================

DiamondBoard::DiamondBoard()
    : bgf::Board<char>(7, 7, BLANK) {
}

bool DiamondBoard::update_board(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    char sym = move.get_symbol();

    if (!inside(x, y, 7, 3) || board[x][y] != BLANK) {
        return false;
    }

    board[x][y] = sym;
    ++n_moves;
    return true;
}

bool DiamondBoard::undo_move(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();

    if (!inside(x, y, 7, 3) || board[x][y] == BLANK) {
        return false;
    }

    board[x][y] = BLANK;
    --n_moves;
    return true;
}

bool DiamondBoard::is_win(const bgf::Player<char>& player) const {
    char s = player.get_symbol();
    bool has3_horizontal = false;
    bool has3_vertical = false;
    bool has3_diagonal_typea = false;
    bool has3_diagonal_typeb = false;

    bool has4_horizontal = false;
    bool has4_vertical = false;
    bool has4_diagonal_typea = false;
    bool has4_diagonal_typeb = false;
    for (int i = 0; i < 7; ++i) {
        for(int c = 0; c < 7; ++c) {
            if(!inside(i, c, 7, 3)) continue;
            //vertical tic-tac-toe victory way
            if(inside(i, c+1, 7,3) && inside(i, c+2, 7,3) && board[i][c+1] == s && board[i][c+2] == s && board[i][c] == s) {
                has3_horizontal = true;
            if(inside(i, c+3, 7,3) && board[i][c+3] == s) {
                has4_horizontal = true;
            }
        }
            // horizontal tic-tac-toe victory way
            if(inside(i+1, c, 7,3) && inside(i+2, c, 7,3) && board[i+1][c] == s && board[i+2][c] == s && board[i][c] == s) {
                has3_vertical = true;
            
            if(inside(i+3, c, 7,3) && board[i+3][c] == s) {
                has4_vertical = true;
            }
        }

            // diagonal tic-tac-toe victory way type a
            if(inside(i+1,c+1, 7,3) && inside(i+2,c+2, 7,3) && board[i+1][c+1] == s && board[i+2][c+2] == s && board[i][c] == s) {
                has3_diagonal_typea = true;
                if(inside(i+3,c+3, 7,3) && board[i+3][c+3] == s) {
                    has4_diagonal_typea = true;
                }
            }

            // diagonal tic-tac-toe victory way type b

            if(inside(i+1,c-1, 7,3) && inside(i+2,c-2, 7,3) && board[i+1][c-1] == s && board[i+2][c-2] == s && board[i][c] == s) {
                has3_diagonal_typeb = true;
                if(inside(i+3,c-3, 7,3) && board[i+3][c-3] == s) {
                    has4_diagonal_typeb = true;
                }
            }


        }
        }
        if(has4_horizontal && (has3_vertical || has3_diagonal_typea || has3_diagonal_typeb)) return true;
        if(has4_vertical && (has3_horizontal || has3_diagonal_typea || has3_diagonal_typeb)) return true;
        if(has4_diagonal_typea && (has3_vertical || has3_horizontal || has3_diagonal_typeb)) return true;
        if(has4_diagonal_typeb && (has3_vertical || has3_diagonal_typea || has3_horizontal)) return true;
        return false;
    }
       




bool DiamondBoard::is_draw(const bgf::Player<char>& player) const {
    return n_moves == 25 && !is_win(player);
}

std::unique_ptr<bgf::Board<char>> DiamondBoard::clone() const {
    return std::make_unique<DiamondBoard>(*this);
}

std::vector<bgf::Move<char>> DiamondBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;
    moves.reserve(25 - n_moves);

    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < columns; ++j) {
            if (inside(i, j, 7, 3) && board[i][j] == BLANK) {
                moves.emplace_back(i, j, symbol);
            }
        }
    }
    return moves;
}

// smart ai implementation
XOMinimaxPlayerDiamond::XOMinimaxPlayerDiamond(std::string name, char symbol)
    : bgf::Player<char>(std::move(name), symbol, bgf::PlayerType::AI) {
}

char XOMinimaxPlayerDiamond::opponent_symbol() const {
    return (this->symbol == 'X') ? 'O' : 'X';
}

int XOMinimaxPlayerDiamond::minimax(bgf::Board<char>& sim_board, int depth, bool is_maximizing) const {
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

std::optional<bgf::Move<char>> XOMinimaxPlayerDiamond::choose_move() {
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

// ==================== DiamondConsoleUI ====================

DiamondConsoleUI::DiamondConsoleUI()
    : bgf::ConsoleUI<char>(3) {
}

std::array<std::shared_ptr<bgf::Player<char>>, 2> DiamondConsoleUI::setup_players() {
    auto create_player = [this](const std::string& label, char symbol) -> std::shared_ptr<bgf::Player<char>> {
        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);

        switch (type) {
        case bgf::PlayerType::RANDOM:
            return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);
        case bgf::PlayerType::AI:
            // smart ai implementation
            return std::make_shared<XOMinimaxPlayerDiamond>(name, symbol);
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

std::optional<bgf::Move<char>> DiamondConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int x, y;
    std::cout << "\n" << player.get_name() << " (" << player.get_symbol()
        << "), enter x and y (0 to 6): ";

    while (!(std::cin >> x >> y) || x < 0 || x > 6 || y < 0 || y > 6) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Please enter two numbers between 0 and 6: ";
    }

    return bgf::Move<char>(x, y, player.get_symbol());
}
