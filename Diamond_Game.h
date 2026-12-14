// File: Diamond_Game.h
// Author: Khaled Sherif Mahmoud Mohamed (ID: 20250210)
// Section: S33, S34
// Description: Board and Console UI classes for Diamond Tic-Tac-Toe (Individual #6).

#pragma once

#include "BoardGame_Framework.h"
#include <array>
#include <memory>
#include <optional>
#include <vector>

// 5x5 diamond-shaped board (13 valid cells); win by forming a 3-line and a 4-line in two different directions
class DiamondBoard : public bgf::Board<char> {
private:
    static constexpr char BLANK = ' ';
    static constexpr char BLOCKED = '#';
    static constexpr int TOTAL_VALID_CELLS = 13;

    bool in_diamond(int r, int c) const;
    bool has_line(char mark, int length, int dr, int dc) const;

public:
    DiamondBoard();

    bool update_board(const bgf::Move<char>& move) override;
    bool is_win(const bgf::Player<char>& player) const override;
    bool is_draw(const bgf::Player<char>& player) const override;

    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;
};

// Console UI for Diamond Tic-Tac-Toe
class DiamondConsoleUI : public bgf::ConsoleUI<char> {
public:
    DiamondConsoleUI();

    std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;
    std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override;
};