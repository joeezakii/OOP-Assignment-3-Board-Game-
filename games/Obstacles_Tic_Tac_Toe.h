#pragma once

#include "../lib/BoardGame_Framework.h"
#include <array>
#include <memory>
#include <optional>
#include <string>
#include <vector>


class Obs_board : public bgf::Board<char> {
	static constexpr char BLANK = ' ';

	public:
		Obs_board();
		bool update_board(const bgf::Move<char>& move) override;
		bool undo_move(const bgf::Move<char>& move) override;
		bool is_win(const bgf::Player<char>& player) const override;
		bool is_draw(const bgf::Player<char>& player) const override;
		std::unique_ptr<bgf::Board<char>> clone() const override;
    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;
};

class XOMinimaxPlayerObs : public bgf::Player<char> {
private:
    char opponent_symbol() const;
    int minimax(bgf::Board<char>& sim_board, int depth, bool is_maximizing) const;
    static constexpr int MAX_DEPTH = 2;
public:
    XOMinimaxPlayerObs(std::string name, char symbol);

    std::optional<bgf::Move<char>> choose_move() override;
}; 

class Obs_console_UI : public bgf::ConsoleUI<char> {
	public:
		Obs_console_UI();
		std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;
		// Optional: May or may not return.
		std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override;
};
