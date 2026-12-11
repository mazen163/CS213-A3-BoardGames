// File: SUS_Game.h
// Author: Mazen Mohamed Mostafa Abdel Megeed (ID: 20240450)
// Section: S33, S34
// Description: Board and Console UI classes for SUS (Individual #1).

#pragma once

#include "BoardGame_Framework.h"
#include <array>
#include <memory>
#include <optional>
#include <vector>

// 3x3 board where players place 'S' or 'U' and score a point for each S-U-S line formed
class SUSBoard : public bgf::Board<char> {
private:
    static constexpr char BLANK = ' ';
    int score_s = 0;
    int score_u = 0;

    bool is_sus_line(char a, char b, char c) const;
    int count_new_sus(int x, int y) const;

public:
    SUSBoard();

    bool update_board(const bgf::Move<char>& move) override;
    bool is_win(const bgf::Player<char>& player) const override;
    bool is_lose(const bgf::Player<char>& player) const override;
    bool is_draw(const bgf::Player<char>& player) const override;

    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;
    int get_score(char symbol) const;
};

// Console UI for SUS (lets Player 1 choose S or U and shows live scores)
class SUSConsoleUI : public bgf::ConsoleUI<char> {
public:
    SUSConsoleUI();

    std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;
    std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override;
};