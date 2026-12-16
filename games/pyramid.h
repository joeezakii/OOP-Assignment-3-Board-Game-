#pragma once

#include "../lib/BoardGame_Framework.h" // Your bgf header
#include <array>
#include <cmath>
#include <iomanip>
#include <memory>
#include <optional>
#include <string>
#include <vector>

class PyramidBoard : public bgf::Board<char> {
private:
    static constexpr char BLANK = ' ';

public:
    // A 3-row, 5-column pyramid: row 0 has col 2; row 1 has cols 1..3; row 2 has cols 0..4
    bool inside(int i, int j) const {
        return i >= 0 && i < 3 && j >= 0 && j < 5 && std::abs(j - 2) <= i;
    }

    PyramidBoard();

    bool update_board(const bgf::Move<char>& move) override;
    bool undo_move(const bgf::Move<char>& move) override;
    bool is_win(const bgf::Player<char>& player) const override;
    bool is_draw(const bgf::Player<char>& player) const override;

    std::unique_ptr<bgf::Board<char>> clone() const override;
    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;
};

class XOMinimaxPlayerPyramid : public bgf::Player<char> {
private:
    static constexpr int MAX_DEPTH = 9;

    char opponent_symbol() const;
    int minimax(bgf::Board<char>& sim_board, int depth, bool is_maximizing) const;

public:
    XOMinimaxPlayerPyramid(std::string name, char symbol);

    std::optional<bgf::Move<char>> choose_move() override;
};

class PyramidConsoleUI : public bgf::ConsoleUI<char> {
public:
    bool inside(int i, int j) const {
        return i >= 0 && i < 3 && j >= 0 && j < 5 && std::abs(j - 2) <= i;
    }

    void display_board_matrix(const std::vector<std::vector<char>>& matrix) const override {
        if (matrix.empty() || matrix[0].empty()) return;

        constexpr int base = 5;
        constexpr int center = 2;
        int box = cell_width + 2; // width of one "| X " cell

        std::cout << "\n    ";
        for (int c = 0; c < base; ++c) {
            std::cout << std::setw(cell_width) << c << "  ";
        }
        std::cout << "\n";

        for (int r = 0; r < 3; ++r) {
            int start_col = center - r;
            int width = 2 * r + 1;

            std::cout << "   " << std::string(start_col * box, ' ')
                      << std::string(width * box + 1, '-') << "\n";

            std::cout << std::setw(2) << r << " "
                      << std::string(start_col * box, ' ') << "|";
            for (int c = start_col; c < start_col + width; ++c) {
                std::cout << std::setw(cell_width) << matrix[r][c] << " |";
            }
            std::cout << "\n";
        }
        std::cout << "   " << std::string(base * box + 1, '-') << "\n" << std::endl;
    }

    PyramidConsoleUI();

    std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;
    std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override;
};
