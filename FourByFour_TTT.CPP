// File: FourByFour_TTT.cpp
// Author: Marwan Rami Mohamed Fawzi (ID: 20250625)
// Section: S33, S34
// Description: Implementation of 4x4 Tic-Tac-Toe rules and console UI.

#include "FourByFour_TTT.h"
#include <cstdlib>
#include <iostream>
#include <limits>
#include <string>

FourByFourBoard::FourByFourBoard()
    : bgf::Board<char>(4, 4, BLANK) {
    board[0] = { 'O', 'X', 'O', 'X' };
    board[3] = { 'X', 'O', 'X', 'O' };
}

bool FourByFourBoard::update_board(const bgf::Move<char>& move) {
    if (!move.has_origin()) return false;

    int fx = *move.get_from_x();
    int fy = *move.get_from_y();
    int tx = move.get_x();
    int ty = move.get_y();

    if (!in_bounds(fx, fy) || !in_bounds(tx, ty)) return false;
    if (board[fx][fy] != move.get_symbol()) return false;
    if (board[tx][ty] != BLANK) return false;
    if (std::abs(tx - fx) + std::abs(ty - fy) != 1) return false;

    board[tx][ty] = board[fx][fy];
    board[fx][fy] = BLANK;
    ++n_moves;
    return true;
}

bool FourByFourBoard::has_three_in_line(char s) const {
    const int dirs[4][2] = { {0, 1}, {1, 0}, {1, 1}, {1, -1} };

    for (int r = 0; r < rows; ++r) {
        for (int c = 0; c < columns; ++c) {
            for (const auto& d : dirs) {
                int count = 0;
                for (int k = 0; k < 3; ++k) {
                    int nr = r + d[0] * k;
                    int nc = c + d[1] * k;
                    if (!in_bounds(nr, nc) || board[nr][nc] != s) break;
                    ++count;
                }
                if (count == 3) return true;
            }
        }
    }
    return false;
}

bool FourByFourBoard::is_win(const bgf::Player<char>& player) const {
    return has_three_in_line(player.get_symbol());
}

bool FourByFourBoard::is_draw(const bgf::Player<char>& player) const {
    if (is_win(player)) return false;
    if (n_moves >= MAX_MOVES) return true;

    char opponent = (player.get_symbol() == 'X') ? 'O' : 'X';
    return get_valid_moves(opponent).empty();
}

bool FourByFourBoard::undo_move(const bgf::Move<char>& move) {
    if (!move.has_origin()) return false;

    int fx = *move.get_from_x();
    int fy = *move.get_from_y();
    int tx = move.get_x();
    int ty = move.get_y();

    if (!in_bounds(fx, fy) || !in_bounds(tx, ty)) return false;
    if (board[tx][ty] != move.get_symbol() || board[fx][fy] != BLANK) return false;

    board[fx][fy] = board[tx][ty];
    board[tx][ty] = BLANK;
    --n_moves;
    return true;
}

std::unique_ptr<bgf::Board<char>> FourByFourBoard::clone() const {
    return std::make_unique<FourByFourBoard>(*this);
}

std::vector<bgf::Move<char>> FourByFourBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;
    const int dx[4] = { -1, 1, 0, 0 };
    const int dy[4] = { 0, 0, -1, 1 };

    for (int r = 0; r < rows; ++r) {
        for (int c = 0; c < columns; ++c) {
            if (board[r][c] != symbol) continue;
            for (int k = 0; k < 4; ++k) {
                int nr = r + dx[k];
                int nc = c + dy[k];
                if (in_bounds(nr, nc) && board[nr][nc] == BLANK) {
                    moves.emplace_back(nr, nc, symbol, r, c);
                }
            }
        }
    }
    return moves;
}

FourByFourUI::FourByFourUI()
    : bgf::ConsoleUI<char>(3) {
}

bgf::PlayerType FourByFourUI::ask_player_type(const std::string& label) {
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

std::array<std::shared_ptr<bgf::Player<char>>, 2> FourByFourUI::setup_players() {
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

std::optional<bgf::Move<char>> FourByFourUI::get_human_move(const bgf::Player<char>& player) {
    std::cout << "\n" << player.get_name() << " (" << player.get_symbol() << ")"
              << ", enter: from_row from_col to_row to_col (0 to 3): ";

    int fx, fy, tx, ty;
    while (!(std::cin >> fx >> fy >> tx >> ty) ||
           fx < 0 || fx > 3 || fy < 0 || fy > 3 ||
           tx < 0 || tx > 3 || ty < 0 || ty > 3) {
        if (std::cin.eof()) return std::nullopt;
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Enter 4 numbers between 0 and 3 (from_r from_c to_r to_c): ";
    }

    return bgf::Move<char>(tx, ty, player.get_symbol(), fx, fy);
}