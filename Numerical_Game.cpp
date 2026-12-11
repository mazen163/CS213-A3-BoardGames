// File: Numerical_Game.cpp
// Authors: Mazen Mohamed Mostafa Abdel Megeed (ID: 20240450)
//          Youssef Khaled Hussain Alamry (ID: 20243066)
//          Khaled Sherif Mahmoud Mohamed (ID: 20250210)
//          Marwan Rami Mohamed Fawzi (ID: 20250625)
// Section: S33, S34
// Description: Implementation of Numerical Tic-Tac-Toe rules and console UI.

#include "Numerical_Game.h"
#include <iostream>
#include <limits>
#include <string>

// --- NumericalBoard ---

NumericalBoard::NumericalBoard()
    : bgf::Board<char>(3, 3, BLANK) {
}

// Make sure all 3 cells are filled before checking if their sum is 15
bool NumericalBoard::line_sums_to_15(char a, char b, char c) const {
    if (a == BLANK || b == BLANK || c == BLANK) {
        return false;
    }
    return (a - '0') + (b - '0') + (c - '0') == 15;
}

bool NumericalBoard::update_board(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    char ch = move.get_symbol();

    if (!in_bounds(x, y) || board[x][y] != BLANK) {
        return false;
    }

    if (ch < '1' || ch > '9') {
        return false;
    }

    int val = ch - '0';
    bool odd_turn = (n_moves % 2 == 0);

    // Player 1 plays odd numbers on even move counts; Player 2 plays even numbers
    if (odd_turn && val % 2 == 0) {
        return false;
    }
    if (!odd_turn && val % 2 != 0) {
        return false;
    }
    if (used_num[val]) {
        return false;
    }

    board[x][y] = ch;
    used_num[val] = true;
    ++n_moves;
    return true;
}

bool NumericalBoard::is_win(const bgf::Player<char>& player) const {
    (void)player;

    for (int i = 0; i < 3; ++i) {
        if (line_sums_to_15(board[i][0], board[i][1], board[i][2]) ||
            line_sums_to_15(board[0][i], board[1][i], board[2][i])) {
            return true;
        }
    }

    return line_sums_to_15(board[0][0], board[1][1], board[2][2]) ||
           line_sums_to_15(board[0][2], board[1][1], board[2][0]);
}

bool NumericalBoard::is_draw(const bgf::Player<char>& player) const {
    return n_moves == 9 && !is_win(player);
}

// Build all valid (row, col, unused number) moves for RandomPlayer
std::vector<bgf::Move<char>> NumericalBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;
    bool want_odd = ((symbol - '0') % 2 != 0);
    int start = want_odd ? 1 : 2;

    for (int num = start; num <= 9; num += 2) {
        if (used_num[num]) continue;

        char ch = static_cast<char>('0' + num);
        for (int i = 0; i < rows; ++i) {
            for (int j = 0; j < columns; ++j) {
                if (board[i][j] == BLANK) {
                    moves.emplace_back(i, j, ch);
                }
            }
        }
    }

    return moves;
}

// --- NumericalConsoleUI ---

NumericalConsoleUI::NumericalConsoleUI()
    : bgf::ConsoleUI<char>(2) {
}

std::array<std::shared_ptr<bgf::Player<char>>, 2> NumericalConsoleUI::setup_players() {
    auto create_player = [this](const std::string& label, char symbol) -> std::shared_ptr<bgf::Player<char>> {
        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);

        if (type == bgf::PlayerType::RANDOM || type == bgf::PlayerType::AI) {
            if (type == bgf::PlayerType::AI) {
                display_message("Smart AI is not implemented for this game. Using Random Computer instead.");
            }
            return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);
        }

        return std::make_shared<bgf::Player<char>>(name, symbol, bgf::PlayerType::HUMAN);
    };

    // '1' marks the Odd player, '2' marks the Even player
    return {
        create_player("Player 1 (Odd: 1,3,5,7,9)", '1'),
        create_player("Player 2 (Even: 2,4,6,8)", '2')
    };
}

std::optional<bgf::Move<char>> NumericalConsoleUI::get_human_move(const bgf::Player<char>& player) {
    bool is_odd = ((player.get_symbol() - '0') % 2 != 0);
    bool used[10] = { false };

    if (const auto* b = player.get_board_ptr()) {
        const auto& grid = b->get_board_matrix();
        for (const auto& row : grid) {
            for (char cell : row) {
                if (cell >= '1' && cell <= '9') {
                    used[cell - '0'] = true;
                }
            }
        }
    }

    std::cout << "\n" << player.get_name() << (is_odd ? " (Odd)" : " (Even)")
              << " - available numbers: ";
    for (int num = is_odd ? 1 : 2; num <= 9; num += 2) {
        if (!used[num]) {
            std::cout << num << " ";
        }
    }
    std::cout << "\nEnter row, col (0 to 2), and number: ";

    int r, c, num;
    while (!(std::cin >> r >> c >> num) || r < 0 || r > 2 || c < 0 || c > 2 ||
           num < 1 || num > 9 || (is_odd && num % 2 == 0) || (!is_odd && num % 2 != 0) ||
           used[num]) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Enter row (0-2), col (0-2), and an available "
                  << (is_odd ? "odd" : "even") << " number: ";
    }

    return bgf::Move<char>(r, c, static_cast<char>('0' + num));
}