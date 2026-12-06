// File: Memory_Game.h
// Authors: Youssef Khaled Hussain Alamry (ID: 20243066)
//          Mazen Mohamed Mostafa Abdel Megeed (ID: 20240450)
// Section: S33, S34
// Description: Board and Console UI classes for Memory Tic-Tac-Toe (Group #13).

#pragma once

#include "BoardGame_Framework.h"
#include <array>
#include <memory>
#include <optional>
#include <vector>

// 3x3 board that keeps real X/O marks internally and hides them as '#' while playing
class MemoryBoard : public bgf::Board<char> {
private:
    static constexpr char BLANK = ' ';
    static constexpr char HIDDEN = '#';

    bool has_three(char s) const;

public:
    MemoryBoard();

    bool update_board(const bgf::Move<char>& move) override;
    bool is_win(const bgf::Player<char>& player) const override;
    bool is_draw(const bgf::Player<char>& player) const override;

    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;
    std::vector<std::vector<char>> get_display_matrix() const override;
};

// Console UI for Memory Tic-Tac-Toe (handles player creation and move input)
class MemoryConsoleUI : public bgf::ConsoleUI<char> {
public:
    MemoryConsoleUI();

    std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;
    std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override;
};