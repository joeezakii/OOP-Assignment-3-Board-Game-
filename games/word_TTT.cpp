#include "word_TTT.h"
#include <algorithm>
#include <cctype>
#include <fstream> // used to read the 3-letter words from dic.txt
#include <iostream>
#include <limits>

// ==================== WordBoard ====================

std::vector<std::string> WordBoard::dictionary;

void WordBoard::load_dictionary() {
    if (!dictionary.empty()) {
        return;
    }

    std::ifstream file("dic.txt");
    if (!file.is_open()) {
        file.open("lib/dic.txt");
    }
    if (!file.is_open()) {
        file.open("../lib/dic.txt");
    }

    std::string word;
    while (file >> word) {
        if (word.size() == 3) {
            for (char& ch : word) {
                ch = static_cast<char>(std::toupper(static_cast<unsigned char>(ch)));
            }
            dictionary.push_back(word);
        }
    }
    std::sort(dictionary.begin(), dictionary.end());
}

WordBoard::WordBoard()
    : bgf::Board<char>(3, 3, BLANK) {
    load_dictionary();
}

bool WordBoard::is_valid_word(char a, char b, char c) const {
    if (a == BLANK || b == BLANK || c == BLANK) {
        return false;
    }
    std::string forward = {a, b, c};
    std::string backward = {c, b, a};
    return std::binary_search(dictionary.begin(), dictionary.end(), forward) ||
           std::binary_search(dictionary.begin(), dictionary.end(), backward);
}

bool WordBoard::update_board(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    char sym = static_cast<char>(std::toupper(static_cast<unsigned char>(move.get_symbol())));

    if (!in_bounds(x, y) || board[x][y] != BLANK || sym < 'A' || sym > 'Z') {
        return false;
    }

    board[x][y] = sym;
    ++n_moves;
    return true;
}

bool WordBoard::undo_move(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();

    if (!in_bounds(x, y) || board[x][y] == BLANK) {
        return false;
    }

    board[x][y] = BLANK;
    --n_moves;
    return true;
}

bool WordBoard::is_win(const bgf::Player<char>& /*player*/) const {
    for (int i = 0; i < 3; ++i) {
        if (is_valid_word(board[i][0], board[i][1], board[i][2]) ||
            is_valid_word(board[0][i], board[1][i], board[2][i])) {
            return true;
        }
    }

    return is_valid_word(board[0][0], board[1][1], board[2][2]) ||
           is_valid_word(board[0][2], board[1][1], board[2][0]);
}

bool WordBoard::is_draw(const bgf::Player<char>& player) const {
    return n_moves == 9 && !is_win(player);
}

std::unique_ptr<bgf::Board<char>> WordBoard::clone() const {
    return std::make_unique<WordBoard>(*this);
}

std::vector<bgf::Move<char>> WordBoard::get_valid_moves(char /*symbol*/) const {
    std::vector<bgf::Move<char>> moves;
    moves.reserve((9 - n_moves) * 26);

    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < columns; ++j) {
            if (board[i][j] == BLANK) {
                for (char letter = 'A'; letter <= 'Z'; ++letter) {
                    moves.emplace_back(i, j, letter);
                }
            }
        }
    }
    return moves;
}

// implementation of smart ai on word
XOMinimaxPlayerWord::XOMinimaxPlayerWord(std::string name, char symbol)
    : bgf::Player<char>(std::move(name), symbol, bgf::PlayerType::AI) {
}

char XOMinimaxPlayerWord::opponent_symbol() const {
    return (this->symbol == '1') ? '2' : '1';
}

int XOMinimaxPlayerWord::minimax(bgf::Board<char>& sim_board, int depth, bool is_maximizing, int alpha, int beta) const {
    bgf::Player<char> self_probe(this->name, this->symbol, bgf::PlayerType::AI);

    // Whoever placed the last letter completed the word
    if (sim_board.is_win(self_probe)) {
        return is_maximizing ? (depth - 10) : (10 - depth);
    }
    if (sim_board.is_draw(self_probe)) return 0;
    if (depth >= MAX_DEPTH) return 0;

    if (is_maximizing) {
        int best_score = std::numeric_limits<int>::min();
        for (const auto& move : sim_board.get_valid_moves(this->symbol)) {
            sim_board.update_board(move);
            best_score = std::max(best_score, minimax(sim_board, depth + 1, false, alpha, beta));
            sim_board.undo_move(move);
            alpha = std::max(alpha, best_score);
            if (beta <= alpha) break;
        }
        return best_score;
    }
    else {
        int best_score = std::numeric_limits<int>::max();
        for (const auto& move : sim_board.get_valid_moves(opponent_symbol())) {
            sim_board.update_board(move);
            best_score = std::min(best_score, minimax(sim_board, depth + 1, true, alpha, beta));
            sim_board.undo_move(move);
            beta = std::min(beta, best_score);
            if (beta <= alpha) break;
        }
        return best_score;
    }
}

std::optional<bgf::Move<char>> XOMinimaxPlayerWord::choose_move() {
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
        int score = minimax(*sim_board, 0, false, best_score, std::numeric_limits<int>::max());
        sim_board->undo_move(move);

        if (score > best_score) {
            best_score = score;
            best_move = move;
        }
    }

    return best_move;
}

// ==================== WordConsoleUI ====================

WordConsoleUI::WordConsoleUI()
    : bgf::ConsoleUI<char>(3) {
}

std::array<std::shared_ptr<bgf::Player<char>>, 2> WordConsoleUI::setup_players() {
    auto create_player = [this](const std::string& label, char symbol) -> std::shared_ptr<bgf::Player<char>> {
        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);

        switch (type) {
        case bgf::PlayerType::RANDOM:
            return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);
        case bgf::PlayerType::AI:
            // implementation of smart ai on word
            return std::make_shared<XOMinimaxPlayerWord>(name, symbol);
        case bgf::PlayerType::HUMAN:
        default:
            return std::make_shared<bgf::Player<char>>(name, symbol, bgf::PlayerType::HUMAN);
        }
        };

    return {
        create_player("Player 1", '1'),
        create_player("Player 2", '2')
    };
}

std::optional<bgf::Move<char>> WordConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int x, y;
    char letter;
    std::cout << "\n" << player.get_name()
        << ", enter row (0 to 2), col (0 to 2), and a letter (A to Z): ";

    while (!(std::cin >> x >> y >> letter) || x < 0 || x > 2 || y < 0 || y > 2 ||
           !std::isalpha(static_cast<unsigned char>(letter))) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Enter row (0-2), col (0-2), and a letter (A-Z): ";
    }

    letter = static_cast<char>(std::toupper(static_cast<unsigned char>(letter)));
    return bgf::Move<char>(x, y, letter);
}
