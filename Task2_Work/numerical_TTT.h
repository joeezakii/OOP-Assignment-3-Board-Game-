#pragma once
 
#include "../lib/BoardGame_Framework.h" // change 1
#include <array>
#include <memory>
#include <optional>
#include <string>
#include <vector>

class XONumericalBoard : public bgf::Board<int> { // change 2
private:
    static constexpr int BLANK = 0; // change 3

    bool is_number_used(int number) const;           // change 4
    bool is_winning_line(int a, int b, int c) const; // change 4

public:
    XONumericalBoard();

    bool update_board(const bgf::Move<int>& move) override;
    bool undo_move(const bgf::Move<int>& move) override;
    bool is_win(const bgf::Player<int>& player) const override;
    bool is_draw(const bgf::Player<int>& player) const override;

    std::unique_ptr<bgf::Board<int>> clone() const override;
    std::vector<bgf::Move<int>> get_valid_moves(int symbol) const override;
};

class XOMinimaxPlayerNumerical : public bgf::Player<int> {
private:
    static constexpr int MAX_DEPTH = 4; // change 5

    int opponent_symbol() const;
    int minimax(bgf::Board<int>& sim_board, int depth, bool is_maximizing) const;

public:
    XOMinimaxPlayerNumerical(std::string name, int symbol);

    std::optional<bgf::Move<int>> choose_move() override;
};

class XOConsoleUINumerical : public bgf::ConsoleUI<int> {
public:
    XOConsoleUINumerical();

    std::array<std::shared_ptr<bgf::Player<int>>, 2> setup_players() override;
    std::optional<bgf::Move<int>> get_human_move(const bgf::Player<int>& player) override;
};
