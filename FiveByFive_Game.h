// File: FiveByFive_Game.h
// Author: Youssef Khaled Hussain Alamry (ID: 20243066)
// Section: S33, S34
// Description: Board and Console UI classes for Game #3: 5x5 Tic-Tac-Toe.
//              Play continues until 24 moves are made (one cell stays empty).
//              The player with the most 3-in-a-row sequences wins.

#pragma once

#include "BoardGame_Framework.h"
#include <array>
#include <memory>
#include <optional>
#include <vector>

// 5x5 board: no Console I/O here, only the game rules
class FiveByFiveBoard : public bgf::Board<char> {
private:
    static constexpr char BLANK = ' ';
    static constexpr int  MAX_MOVES = 24;   // one cell is left empty

    // Count every 3-in-a-row sequence (row, column, both diagonals) of symbol s
    int count_triples(char s) const;

    // Return the other player's symbol
    static char opponent_of(char s) { return s == 'X' ? 'O' : 'X'; }

public:
    FiveByFiveBoard();

    int get_score(char s) const { return count_triples(s); }

    bool update_board(const bgf::Move<char>& move) override;
    bool is_win(const bgf::Player<char>& player) const override;
    bool is_lose(const bgf::Player<char>& player) const override;
    bool is_draw(const bgf::Player<char>& player) const override;

    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;
};

// Console UI for 5x5 Tic-Tac-Toe (handles player creation and move input)
class FiveByFiveConsoleUI : public bgf::ConsoleUI<char> {
public:
    FiveByFiveConsoleUI();

    std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;
    std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override;
};