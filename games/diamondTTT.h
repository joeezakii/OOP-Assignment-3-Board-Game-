#pragma once
 
#include "../lib/BoardGame_Framework.h" // Your bgf header
#include <algorithm>
#include <array>
#include <cmath>
#include <memory>
#include <optional>
#include <string>
#include <vector>

class DiamondBoard : public bgf::Board<char> {
private:
    static constexpr char BLANK = ' ';

public:
        bool inside (int i, int j, int size, int center) const {
            return j >= 0 && j < size && i >= 0 && i < size &&
                   std::abs(i - center) + std::abs(j - center) <= center;
        };
    DiamondBoard();

    bool update_board(const bgf::Move<char>& move) override;
    bool undo_move(const bgf::Move<char>& move) override;
    bool is_win(const bgf::Player<char>& player) const override;
    bool is_draw(const bgf::Player<char>& player) const override;

    std::unique_ptr<bgf::Board<char>> clone() const override;
    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;
};

class DiamondConsoleUI : public bgf::ConsoleUI<char> {
	public:
        bool inside (int i, int j, int size, int center) const {
            return j >= 0 && j < size &&
                   std::abs(i - center) + std::abs(j - center) <= center;
        };
	void draw_padding(int padding, int cell_width) const {
		for (int i=0; i<padding; i++) {
                    std::cout << std::string(cell_width, ' ');
		}
	}
	void draw_line (int padding, int width, int cell_width) const {
		draw_padding(padding, cell_width);
		for (int i=0; i<width*(cell_width+1); i++) {
			std::cout << '-';
		}
	}
    void display_board_matrix(const std::vector<std::vector<char>>& matrix) const override {
        if (matrix.empty() || matrix[0].empty()) return;

        constexpr int base = 7;
        constexpr int center = 3;
        int box = cell_width + 2;

        std::cout << "\n    ";
        for (int c = 0; c < base; ++c) {
            std::cout << std::setw(cell_width) << c << "  ";
        }
        std::cout << "\n";

        for (int r = 0; r < base; ++r) {
            int dist = std::abs(r - center);
            int start_col = dist;
            int width = base - 2 * dist;

            int prev_dist = (r == 0) ? dist : std::abs((r - 1) - center);
            int line_start = std::min(dist, prev_dist);
            int line_width = base - 2 * line_start;
            std::cout << "   " << std::string(line_start * box, ' ')
                      << std::string(line_width * box + 1, '-') << "\n";

            std::cout << std::setw(2) << r << " "
                      << std::string(start_col * box, ' ') << "|";
            for (int c = start_col; c < start_col + width; ++c) {
                std::cout << std::setw(cell_width) << matrix[r][c] << " |";
            }
            std::cout << "\n";
        }

        std::cout << "   " << std::string(center * box, ' ')
                  << std::string(box + 1, '-') << "\n" << std::endl;
    }
		DiamondConsoleUI();

    std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;
    std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override;
};

// smart ai declaration
class XOMinimaxPlayerDiamond : public bgf::Player<char> {
private:
    char opponent_symbol() const;
    int minimax(bgf::Board<char>& sim_board, int depth, bool is_maximizing) const;
    static constexpr int MAX_DEPTH = 2;
public:
    XOMinimaxPlayerDiamond(std::string name, char symbol);

    std::optional<bgf::Move<char>> choose_move() override;
};

