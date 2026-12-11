// File: Numerical_Game.h
// Authors: Mazen Mohamed Mostafa Abdel Megeed (ID: 20240450)
//          Youssef Khaled Hussain Alamry (ID: 20243066)
//          Khaled Sherif Mahmoud Mohamed (ID: 20250210)
//          Marwan Rami Mohamed Fawzi (ID: 20250625)
// Section: S33, S34
// Description: Board and Console UI classes for Numerical Tic-Tac-Toe (Group #9).

#pragma once

#include "BoardGame_Framework.h"
#include <array>
#include <memory>
#include <optional>
#include <vector>

// 3x3 board where Player 1 places odd numbers (1-9) and Player 2 places even numbers (2-8)
class NumericalBoard : public bgf::Board<char> {
private:
    static constexpr char BLANK = ' ';
    bool used_num[10] = { false };

    bool line_sums_to_15(char a, char b, char c) const;

public:
    NumericalBoard();

    bool update_board(const bgf::Move<char>& move) override;
    bool is_win(const bgf::Player<char>& player) const override;
    bool is_draw(const bgf::Player<char>& player) const override;

    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;
};

// Console UI for Numerical Tic-Tac-Toe (shows remaining numbers and reads row, col, number)
class NumericalConsoleUI : public bgf::ConsoleUI<char> {
public:
    NumericalConsoleUI();

    std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;
    std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override;
};