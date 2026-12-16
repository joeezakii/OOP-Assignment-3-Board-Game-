#pragma once

#include "../lib/BoardGame_Framework.h" // Your bgf header
#include <array>
#include <fstream>
#include <memory>
#include <optional>
#include <string>
#include <vector>

class WordBoard : public bgf::Board<char> {
private:
    static constexpr char BLANK = ' ';
    static std::vector<std::string> dictionary;

    static void load_dictionary();
    bool is_valid_word(char a, char b, char c) const;

public:
    WordBoard();

    bool update_board(const bgf::Move<char>& move) override;
    bool undo_move(const bgf::Move<char>& move) override;
    bool is_win(const bgf::Player<char>& player) const override;
    bool is_draw(const bgf::Player<char>& player) const override;

    std::unique_ptr<bgf::Board<char>> clone() const override;
    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;
};

class WordConsoleUI : public bgf::ConsoleUI<char> {
public:
    WordConsoleUI();

    std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;
    std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override;
};

class XOMinimaxPlayerWord : public bgf::Player<char> {
private:
    static constexpr int MAX_DEPTH = 1;

    char opponent_symbol() const;
    int minimax(bgf::Board<char>& sim_board, int depth, bool is_maximizing, int alpha, int beta) const;

public:
    XOMinimaxPlayerWord(std::string name, char symbol);

    std::optional<bgf::Move<char>> choose_move() override;
};
