#pragma once
 
#include "../lib/BoardGame_Framework.h" // Your bgf header
#include <array>
#include <memory>
#include <optional>
#include <string>
#include <vector>

class XOBoard4x4 : public bgf::Board<char> {
private:
    static constexpr char BLANK = ' ';

public:
    XOBoard4x4();

    bool update_board(const bgf::Move<char>& move) override;
    bool undo_move(const bgf::Move<char>& move) override;
    bool is_win(const bgf::Player<char>& player) const override;
    bool is_draw(const bgf::Player<char>& player) const override;
    // change 1: removed is_lose override (first player to align 3 wins immediately on their own turn)
    std::unique_ptr<bgf::Board<char>> clone() const override;
    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;
};

class XOMinimaxPlayer4x4 : public bgf::Player<char> {
private:
    char opponent_symbol() const;
    int minimax(bgf::Board<char>& sim_board, int depth, bool is_maximizing) const;
    static constexpr int MAX_DEPTH = 5; // change 2: ~6-8 sliding moves per turn allows deeper 5-ply lookahead
public:
    XOMinimaxPlayer4x4(std::string name, char symbol);

    std::optional<bgf::Move<char>> choose_move() override;
};

class XOConsoleUI4x4 : public bgf::ConsoleUI<char> {
public:
    XOConsoleUI4x4();

    std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;
    std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override;
};
