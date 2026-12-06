// File: Infinity_Game.cpp
// Author: Marwan Rami Mohamed Fawzi (ID: 20250625)
// Section: S33, S34
// Description: Implementation of Infinity Tic-Tac-Toe FIFO mark removal and console UI.

#include "Infinity_Game.h"
#include <iostream>
#include <limits>
#include <string>

// --- InfinityBoard ---

InfinityBoard::InfinityBoard()
    : bgf::Board<char>(3, 3, BLANK) {
}

bool InfinityBoard::update_board(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    char sym = move.get_symbol();

    if (!in_bounds(x, y) || board[x][y] != BLANK) {
        return false;
    }

    board[x][y] = sym;
    move_history.push({ x, y });
    ++n_moves;

    // Starting from move 7, remove the oldest mark so at most 6 remain on the board
    if (move_history.size() > 6) {
        auto oldest = move_history.front();
        move_history.pop();
        board[oldest.first][oldest.second] = BLANK;
    }

    return true;
}

bool InfinityBoard::is_win(const bgf::Player<char>& player) const {
    char s = player.get_symbol();

    // Check rows and columns
    for (int i = 0; i < 3; ++i) {
        if ((board[i][0] == s && board[i][1] == s && board[i][2] == s) ||
            (board[0][i] == s && board[1][i] == s && board[2][i] == s)) {
            return true;
        }
    }

    // Check main and anti diagonals
    return (board[0][0] == s && board[1][1] == s && board[2][2] == s) ||
           (board[0][2] == s && board[1][1] == s && board[2][0] == s);
}

// No draws in Infinity Tic-Tac-Toe since older marks keep clearing
bool InfinityBoard::is_draw(const bgf::Player<char>& player) const {
    (void)player;
    return false;
}

std::vector<bgf::Move<char>> InfinityBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;
    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < columns; ++j) {
            if (board[i][j] == BLANK) {
                moves.emplace_back(i, j, symbol);
            }
        }
    }
    return moves;
}

// --- InfinityConsoleUI ---

InfinityConsoleUI::InfinityConsoleUI()
    : bgf::ConsoleUI<char>(2) {
}

std::array<std::shared_ptr<bgf::Player<char>>, 2> InfinityConsoleUI::setup_players() {
    auto create_player = [this](const std::string& label, char symbol) -> std::shared_ptr<bgf::Player<char>> {
        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);

        if (type == bgf::PlayerType::RANDOM || type == bgf::PlayerType::AI) {
            if (type == bgf::PlayerType::AI) {
                display_message("Smart AI is not implemented in Part 1. Using Random Computer instead.");
            }
            return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);
        }

        return std::make_shared<bgf::Player<char>>(name, symbol, bgf::PlayerType::HUMAN);
    };

    return {
        create_player("Player X", 'X'),
        create_player("Player O", 'O')
    };
}

std::optional<bgf::Move<char>> InfinityConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int r, c;
    std::cout << "\n" << player.get_name() << " (" << player.get_symbol()
              << "), enter row and col (0 to 2): ";

    while (!(std::cin >> r >> c) || r < 0 || r > 2 || c < 0 || c > 2) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Enter row and col between 0 and 2: ";
    }

    return bgf::Move<char>(r, c, player.get_symbol());
}