// File: Misere_Game.cpp
// Author: Khaled Sherif Mahmoud Mohamed (ID: 20250210)
// Section: S33, S34
// Description: Implementation of Misere Tic-Tac-Toe rules and console UI.

#include "Misere_Game.h"
#include <iostream>
#include <limits>
#include <string>

// --- MisereBoard ---

MisereBoard::MisereBoard()
    : bgf::Board<char>(3, 3, BLANK) {
}

bool MisereBoard::has_three(char mark) const {
    for (int i = 0; i < 3; ++i) {
        if (board[i][0] == mark && board[i][1] == mark && board[i][2] == mark) {
            return true;
        }
        if (board[0][i] == mark && board[1][i] == mark && board[2][i] == mark) {
            return true;
        }
    }

    if (board[0][0] == mark && board[1][1] == mark && board[2][2] == mark) {
        return true;
    }
    if (board[0][2] == mark && board[1][1] == mark && board[2][0] == mark) {
        return true;
    }

    return false;
}

bool MisereBoard::update_board(const bgf::Move<char>& move) {
    int r = move.get_x();
    int c = move.get_y();

    if (!in_bounds(r, c) || board[r][c] != BLANK) {
        return false;
    }

    board[r][c] = move.get_symbol();
    ++n_moves;
    return true;
}

// In Misere, completing 3-in-a-row is a loss rather than a win
bool MisereBoard::is_win(const bgf::Player<char>& player) const {
    (void)player;
    return false;
}

bool MisereBoard::is_lose(const bgf::Player<char>& player) const {
    return has_three(player.get_symbol());
}

bool MisereBoard::is_draw(const bgf::Player<char>& player) const {
    return n_moves == 9 && !is_lose(player);
}

std::vector<bgf::Move<char>> MisereBoard::get_valid_moves(char symbol) const {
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

// --- MisereConsoleUI ---

MisereConsoleUI::MisereConsoleUI()
    : bgf::ConsoleUI<char>(2) {
}

std::array<std::shared_ptr<bgf::Player<char>>, 2> MisereConsoleUI::setup_players() {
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

    display_message("Misere Tic-Tac-Toe: Avoid making 3 in a row!");
    return {
        make_player("Player X", 'X'),
        make_player("Player O", 'O')
    };
}

std::optional<bgf::Move<char>> MisereConsoleUI::get_human_move(const bgf::Player<char>& player) {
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