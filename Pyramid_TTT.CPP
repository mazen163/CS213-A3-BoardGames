// File: Pyramid_TTT.cpp
// Author: Marwan Rami Mohamed Fawzi (ID: 20250625)
// Section: S33, S34
// Description: Implementation of Pyramid Tic-Tac-Toe rules and console UI.

#include "Pyramid_TTT.h"
#include <iostream>
#include <limits>
#include <string>

PyramidBoard::PyramidBoard()
    : bgf::Board<char>(3, 5, INVALID) {
    board[0][2] = BLANK;
    for (int c = 1; c <= 3; ++c) board[1][c] = BLANK;
    for (int c = 0; c <= 4; ++c) board[2][c] = BLANK;
}

bool PyramidBoard::is_playable(int x, int y) const {
    return in_bounds(x, y) && board[x][y] != INVALID;
}

bool PyramidBoard::update_board(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();

    if (!is_playable(x, y)) return false;
    if (board[x][y] != BLANK) return false;

    board[x][y] = move.get_symbol();
    ++n_moves;
    return true;
}

bool PyramidBoard::has_three_in_line(char s) const {
    const int dirs[4][2] = { {0, 1}, {1, 0}, {1, 1}, {1, -1} };

    for (int r = 0; r < rows; ++r) {
        for (int c = 0; c < columns; ++c) {
            for (const auto& d : dirs) {
                int count = 0;
                for (int k = 0; k < 3; ++k) {
                    int nr = r + d[0] * k;
                    int nc = c + d[1] * k;
                    if (!is_playable(nr, nc) || board[nr][nc] != s) break;
                    ++count;
                }
                if (count == 3) return true;
            }
        }
    }
    return false;
}

bool PyramidBoard::is_win(const bgf::Player<char>& player) const {
    return has_three_in_line(player.get_symbol());
}

bool PyramidBoard::is_draw(const bgf::Player<char>& player) const {
    return n_moves == 9 && !is_win(player);
}

bool PyramidBoard::undo_move(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();

    if (!is_playable(x, y) || board[x][y] != move.get_symbol()) return false;

    board[x][y] = BLANK;
    --n_moves;
    return true;
}

std::unique_ptr<bgf::Board<char>> PyramidBoard::clone() const {
    return std::make_unique<PyramidBoard>(*this);
}

std::vector<bgf::Move<char>> PyramidBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;
    for (int r = 0; r < rows; ++r) {
        for (int c = 0; c < columns; ++c) {
            if (board[r][c] == BLANK) {
                moves.emplace_back(r, c, symbol);
            }
        }
    }
    return moves;
}

std::vector<std::vector<char>> PyramidBoard::get_display_matrix() const {
    std::vector<std::vector<char>> shown = board;
    for (auto& row : shown) {
        for (auto& cell : row) {
            if (cell == INVALID) cell = ' ';
        }
    }
    return shown;
}

PyramidUI::PyramidUI()
    : bgf::ConsoleUI<char>(3) {
}

bgf::PlayerType PyramidUI::ask_player_type(const std::string& label) {
    std::cout << "Choose " << label << " type:\n"
              << "1. Human\n"
              << "2. Random Computer\n> ";
    int choice = 0;
    while (!(std::cin >> choice) || (choice != 1 && choice != 2)) {
        if (std::cin.eof()) return bgf::PlayerType::RANDOM;
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid choice. Enter 1 or 2: ";
    }
    return choice == 1 ? bgf::PlayerType::HUMAN : bgf::PlayerType::RANDOM;
}

std::array<std::shared_ptr<bgf::Player<char>>, 2> PyramidUI::setup_players() {
    std::array<std::shared_ptr<bgf::Player<char>>, 2> players;
    const char symbols[2] = { 'X', 'O' };

    for (int i = 0; i < 2; ++i) {
        std::string label = "Player " + std::to_string(i + 1) + " (" + symbols[i] + ")";
        bgf::PlayerType type = ask_player_type(label);

        if (type == bgf::PlayerType::HUMAN) {
            std::string name = prompt_player_name(label);
            players[i] = std::make_shared<bgf::Player<char>>(name, symbols[i], type);
        } else {
            players[i] = std::make_shared<bgf::RandomPlayer<char>>(
                std::string("Computer ") + symbols[i], symbols[i]);
        }
    }
    return players;
}

std::optional<bgf::Move<char>> PyramidUI::get_human_move(const bgf::Player<char>& player) {
    std::cout << "\n" << player.get_name() << " (" << player.get_symbol() << ")"
              << ", enter row (0 to 2) and col (0 to 4): ";

    int x, y;
    while (!(std::cin >> x >> y) || x < 0 || x > 2 || y < 0 || y > 4) {
        if (std::cin.eof()) return std::nullopt;
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Enter row (0 to 2) and col (0 to 4): ";
    }

    return bgf::Move<char>(x, y, player.get_symbol());
}