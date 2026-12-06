// File: Infinity_Game.h
// Author: Khaled Sherif Mahmoud Mohamed (ID: 20250210)
// Section: S33, S34
// Description: Header for Infinity Tic-Tac-Toe (Group #11) board and console UI.

#pragma once

#include "BoardGame_Framework.h"
#include <array>
#include <memory>
#include <optional>
#include <queue>
#include <utility>
#include <vector>

// 3x3 board that removes the oldest mark once more than 6 marks are on the grid
class InfinityBoard : public bgf::Board<char> {
private:
    static constexpr char BLANK = ' ';
    std::queue<std::pair<int, int>> move_history; // stores moves in FIFO order

public:
    InfinityBoard();

    bool update_board(const bgf::Move<char>& move) override;
    bool is_win(const bgf::Player<char>& player) const override;
    bool is_draw(const bgf::Player<char>& player) const override;

    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;
};

// Console UI for Infinity Tic-Tac-Toe
class InfinityConsoleUI : public bgf::ConsoleUI<char> {
public:
    InfinityConsoleUI();

    std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;
    std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override;
};