// File: Memory_Game.cpp
// Authors: Youssef Khaled Hussain Alamry (ID: 20243066)
//          Mazen Mohamed Mostafa Abdel Megeed (ID: 20240450)
// Section: S33, S34
// Description: Implementation of Memory Tic-Tac-Toe rules and hidden display logic.

#include "Memory_Game.h"
#include <iostream>
#include <limits>
#include <string>

// --- MemoryBoard ---

MemoryBoard::MemoryBoard()
    : bgf::Board<char>(3, 3, BLANK) {
}

// Check rows, columns, and both diagonals for 3 matching marks
bool MemoryBoard::has_three(char s) const {
    for (int i = 0; i < 3; ++i) {
        if ((board[i][0] == s && board[i][1] == s && board[i][2] == s) ||
            (board[0][i] == s && board[1][i] == s && board[2][i] == s)) {
            return true;
        }
    }

    return (board[0][0] == s && board[1][1] == s && board[2][2] == s) ||
           (board[0][2] == s && board[1][1] == s && board[2][0] == s);
}

bool MemoryBoard::update_board(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    char sym = move.get_symbol();

    if (!in_bounds(x, y) || board[x][y] != BLANK) {
        return false;
    }

    board[x][y] = sym;
    ++n_moves;
    return true;
}

bool MemoryBoard::is_win(const bgf::Player<char>& player) const {
    return has_three(player.get_symbol());
}

bool MemoryBoard::is_draw(const bgf::Player<char>& player) const {
    return n_moves == 9 && !is_win(player);
}

// Return all empty cells so RandomPlayer can pick a valid move
std::vector<bgf::Move<char>> MemoryBoard::get_valid_moves(char symbol) const {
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

// Show '#' instead of X/O during the game, then reveal the real board when it ends
std::vector<std::vector<char>> MemoryBoard::get_display_matrix() const {
    bool finished = has_three('X') || has_three('O') || n_moves == 9;
    if (finished) {
        return board;
    }

    std::vector<std::vector<char>> masked(rows, std::vector<char>(columns, BLANK));
    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < columns; ++j) {
            if (board[i][j] != BLANK) {
                masked[i][j] = HIDDEN;
            }
        }
    }
    return masked;
}

// --- MemoryConsoleUI ---

MemoryConsoleUI::MemoryConsoleUI()
    : bgf::ConsoleUI<char>(2) {
}

std::array<std::shared_ptr<bgf::Player<char>>, 2> MemoryConsoleUI::setup_players() {
    auto create_player = [this](const std::string& label, char symbol) -> std::shared_ptr<bgf::Player<char>> {
        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);

        if (type == bgf::PlayerType::RANDOM || type == bgf::PlayerType::AI) {
            // Part 1 uses RandomPlayer for computer opponents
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

std::optional<bgf::Move<char>> MemoryConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int r, c;
    std::cout << "\n" << player.get_name() << " (" << player.get_symbol()
              << "), enter row and col (0 to 2): ";

    // Keep asking until valid integers inside 0..2 are entered
    while (!(std::cin >> r >> c) || r < 0 || r > 2 || c < 0 || c > 2) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Enter row and col between 0 and 2: ";
    }

    return bgf::Move<char>(r, c, player.get_symbol());
}