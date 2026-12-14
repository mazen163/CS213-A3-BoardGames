// File: Diamond_Game.cpp
// Author: Khaled Sherif Mahmoud Mohamed (ID: 20250210)
// Section: S33, S34
// Description: Implementation of Diamond Tic-Tac-Toe board mask, dual-line win check, and console UI.

#include "Diamond_Game.h"
#include <cstdlib>
#include <iostream>
#include <limits>
#include <string>

// --- DiamondBoard ---

DiamondBoard::DiamondBoard()
    : bgf::Board<char>(5, 5, BLANK) {
    for (int r = 0; r < rows; ++r) {
        for (int c = 0; c < columns; ++c) {
            if (!in_diamond(r, c)) {
                board[r][c] = BLOCKED;
            }
        }
    }
}

// Valid diamond cells satisfy Manhattan distance <= 2 from center (2, 2)
bool DiamondBoard::in_diamond(int r, int c) const {
    return in_bounds(r, c) && (std::abs(r - 2) + std::abs(c - 2) <= 2);
}

bool DiamondBoard::has_line(char mark, int length, int dr, int dc) const {
    for (int r = 0; r < rows; ++r) {
        for (int c = 0; c < columns; ++c) {
            bool ok = true;
            for (int step = 0; step < length; ++step) {
                int nr = r + step * dr;
                int nc = c + step * dc;
                if (!in_diamond(nr, nc) || board[nr][nc] != mark) {
                    ok = false;
                    break;
                }
            }
            if (ok) {
                return true;
            }
        }
    }
    return false;
}

bool DiamondBoard::update_board(const bgf::Move<char>& move) {
    int r = move.get_x();
    int c = move.get_y();

    if (!in_diamond(r, c) || board[r][c] != BLANK) {
        return false;
    }

    board[r][c] = move.get_symbol();
    ++n_moves;
    return true;
}

bool DiamondBoard::is_win(const bgf::Player<char>& player) const {
    static constexpr int dirs[4][2] = {
        { 0, 1 },  // horizontal
        { 1, 0 },  // vertical
        { 1, 1 },  // main diagonal
        { 1, -1 }  // anti-diagonal
    };

    char mark = player.get_symbol();
    bool line4[4] = { false, false, false, false };
    bool line3[4] = { false, false, false, false };

    for (int d = 0; d < 4; ++d) {
        line4[d] = has_line(mark, 4, dirs[d][0], dirs[d][1]);
        line3[d] = has_line(mark, 3, dirs[d][0], dirs[d][1]);
    }

    // Must have a line of 4 and a line of 3 in two different directions
    for (int d4 = 0; d4 < 4; ++d4) {
        if (!line4[d4]) continue;
        for (int d3 = 0; d3 < 4; ++d3) {
            if (d3 != d4 && line3[d3]) {
                return true;
            }
        }
    }

    return false;
}

bool DiamondBoard::is_draw(const bgf::Player<char>& player) const {
    return n_moves == TOTAL_VALID_CELLS && !is_win(player);
}

std::vector<bgf::Move<char>> DiamondBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;
    for (int r = 0; r < rows; ++r) {
        for (int c = 0; c < columns; ++c) {
            if (in_diamond(r, c) && board[r][c] == BLANK) {
                moves.emplace_back(r, c, symbol);
            }
        }
    }
    return moves;
}

// --- DiamondConsoleUI ---

DiamondConsoleUI::DiamondConsoleUI()
    : bgf::ConsoleUI<char>(2) {
}

std::array<std::shared_ptr<bgf::Player<char>>, 2> DiamondConsoleUI::setup_players() {
    auto make_player = [this](const std::string& label, char sym) -> std::shared_ptr<bgf::Player<char>> {
        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);

        if (type == bgf::PlayerType::RANDOM || type == bgf::PlayerType::AI) {
            if (type == bgf::PlayerType::AI) {
                display_message("Smart AI is not implemented yet. Using Random Computer instead.");
            }
            return std::make_shared<bgf::RandomPlayer<char>>(name, sym);
        }

        return std::make_shared<bgf::Player<char>>(name, sym, bgf::PlayerType::HUMAN);
    };

    display_message("Diamond Tic-Tac-Toe: '#' cells are blocked. Win with a 3-line and 4-line in different directions.");
    return {
        make_player("Player X", 'X'),
        make_player("Player O", 'O')
    };
}

std::optional<bgf::Move<char>> DiamondConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int r, c;
    std::cout << "\n" << player.get_name() << " (" << player.get_symbol()
              << "), enter row and col (0 to 4): ";

    while (!(std::cin >> r >> c) || r < 0 || r > 4 || c < 0 || c > 4) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Enter row and col between 0 and 4: ";
    }

    return bgf::Move<char>(r, c, player.get_symbol());
}