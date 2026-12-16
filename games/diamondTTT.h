#pragma once
 
#include "../lib/BoardGame_Framework.h" // Your bgf header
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
            return j >= 0 && j < size &&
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
	int n = matrix.size();
	int base = 7;
	int center = base / 2;
	int moving_center = center;
	int index = 1;
	int width = (2*index - 1);
	int fi = center;
	std::cout << std::string(cell_width, ' ');
	for (int i=0; i<base; i++) {
		std::cout << std::string(cell_width/2, ' ');
	    	std::cout << i;
		std::cout << std::string(cell_width/2, ' ');
	}
	while (width <= base) {
		std::cout << "\n";
		draw_line(base-moving_center, width, cell_width);
		std::cout << "\n";
		std::cout << std::setw(cell_width) << index -1;
		draw_padding(base-moving_center-1, cell_width);
		std::cout << '|';
		int mover = fi;
		for (int i=0; i<=width; i++) {
			if (inside(index-1, mover, base, center)) {
			    std::cout << std::setw(cell_width) << matrix[index-1][mover];
				std::cout << '|';
			}
		    mover++;
		}
		index++;
		width = (2*index - 1);
		moving_center++;
		fi--;
	}

	// while (width > 0) {
	// 	for (int i=0; i<base-center-1; i++) {
	// 	    std::cout << std::string(cell_width, ' ');
	// 	}
	// 	for (int i=0; i<width; i++) {
                    // std::cout << std::setw(cell_width) << matrix[i][index-1];
	// 	}
	// 	for (int i=0; i<base-center-1; i++) {
	// 	    std::cout << std::string(cell_width, ' ');
	// 	}
	// 	std::cout << std::endl;
	// 	index--;
	// 	width = (2*index - 1);
	// 	center--;
	// }
    }
    DiamondConsoleUI();

    std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;
    std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override;
};

