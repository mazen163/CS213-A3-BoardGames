// File: WordTicTacToe_Game.h
// Author: Youssef Khaled Hussain Alamry (ID: 20243066)
// Section: S33, S34
// Description: Board and Console UI classes for Game #4: Word Tic-Tac-Toe.
//              3x3 board where players place letters; the first player who forms
//              a valid 3-letter English word (from dic.txt) in a row, column or
//              diagonal wins.

#pragma once

#include "BoardGame_Framework.h"
#include <array>
#include <memory>
#include <optional>
#include <string>
#include <unordered_set>
#include <vector>

// 3x3 letter board: no Console I/O here, only the game rules
class WordBoard : public bgf::Board<char> {
public:
    // Players need a symbol to be told apart; the letters they place are chosen per move
    static constexpr char FIRST_ID = '1';
    static constexpr char SECOND_ID = '2';

private:
    static constexpr char BLANK = ' ';

    std::unordered_set<std::string> dictionary; // all 3-letter words, uppercase
    bool loaded = false;
    int winner = -1;                            // 0 = first player, 1 = second, -1 = nobody yet

    bool is_word(const std::string& w) const;
    bool line_has_word(int x1, int y1, int x2, int y2, int x3, int y3) const;
    bool any_word_on_board() const;

public:
    explicit WordBoard(const std::string& dictionary_path = "dic.txt");

    bool is_dictionary_loaded() const { return loaded; }

    bool update_board(const bgf::Move<char>& move) override;
    bool is_win(const bgf::Player<char>& player) const override;
    bool is_draw(const bgf::Player<char>& player) const override;

    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;
};

// Console UI for Word Tic-Tac-Toe (handles player creation and move input)
class WordConsoleUI : public bgf::ConsoleUI<char> {
public:
    WordConsoleUI();

    std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;
    std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override;
};