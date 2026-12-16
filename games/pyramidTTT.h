#pragma once
 
#include "../lib/BoardGame_Framework.h" // Your bgf header
#include <array>
#include <cmath>
#include <iostream>
#include <memory>
#include <optional>
#include <string>
#include <vector>
#include <format>

class PyramidBoard : public bgf::Board<char> {
private:
    static constexpr char BLANK = ' ';

public:
        bool inside (int i, int j, int size, int center) const {
		return i >= 0 && i < 3 && j >= 0 && j < size && std::abs(j - center) <= i;
        };
    PyramidBoard();

    bool update_board(const bgf::Move<char>& move) override;
    bool undo_move(const bgf::Move<char>& move) override;
    bool is_win(const bgf::Player<char>& player) const override;
    bool is_draw(const bgf::Player<char>& player) const override;

    std::unique_ptr<bgf::Board<char>> clone() const override;
    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;
};

class PyramidConsoleUI : public bgf::ConsoleUI<char> {
	private:
        bool inside (int i, int j, int size, int center) const {
		return i >= 0 && i < 3 && j >= 0 && j < size && std::abs(j - center) <= i;
        };
	void draw_padding(int padding, int cell_width) const {
		for (int i=0; i<padding; i++) {
                    std::cout << std::string(cell_width, ' ');
		}
	}
	void draw_line (int padding, int width, int cell_width) const {
		draw_padding(padding, cell_width);
		for (int i=0; i<width*(cell_width+1)+1; i++) {
			std::cout << '-';
		}
	}
	void print_centered(const std::string& text, int colWidth) const {
	    int padLeft = (colWidth - text.length()) / 2;
	    int padRight = colWidth - text.length() - padLeft;

	    std::cout << std::setw(padLeft + text.length()) <<
		    	 std::right << text
		      << std::setw(padRight) << "";
	}
	void draw_index_header(int base) const {
		for (int i=0; i<base; i++) {
			print_centered(std::to_string(i), cell_width + 1);
		}
	}

	public:
    void display_board_matrix(const std::vector<std::vector<char>>& matrix) const override {
        if (matrix.empty() || matrix[0].empty()) return;
	int base = 5;
	int center = base / 2;
	int moving_center = center;
	int index = 1;
	int width = (2*index - 1);
	int fi = center;

	
	std::cout << std::string(cell_width, ' ');
	draw_index_header(base);
	while (width <= base) {
		std::cout << "\n";
		std::cout << ' ';
		draw_line(base-moving_center, width, cell_width);

		std::cout << "\n";

		print_centered(std::to_string(index-1), cell_width);
		std::cout << ' ';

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

	std::cout << "\n";
    }
    PyramidConsoleUI();

    std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;
    std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override;
};

