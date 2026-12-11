// File: FourInARow_Game.h
// Author: Mazen Mohamed Mostafa Abdel Megeed (ID: 20240450)
// Section: S33, S34
// Description: Board and Console UI classes for Four-in-a-row (Individual #2).

#pragma once

#include "BoardGame_Framework.h"
#include <array>
#include <memory>
#include <optional>
#include <vector>

// 6x7 Connect-Four board where each mark drops to the lowest empty row in the chosen column
class FourInARowBoard : public bgf::Board<char> {
private:
    static constexpr char BLANK = ' ';

    int lowest_empty_row(int col) const;

public:
    FourInARowBoard();

    bool update_board(const bgf::Move<char>& move) override;
    bool is_win(const bgf::Player<char>& player) const override;
    bool is_draw(const bgf::Player<char>& player) const override;

    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;
};

// Console UI for Four-in-a-row (reads column index 0 to 6)
class FourInARowConsoleUI : public bgf::ConsoleUI<char> {
public:
    FourInARowConsoleUI();

    std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;
    std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override;
};