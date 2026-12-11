// File: SUS_Game.cpp
// Author: Mazen Mohamed Mostafa Abdel Megeed (ID: 20240450)
// Section: S33, S34
// Description: Implementation of SUS scoring rules and console UI.

#include "SUS_Game.h"
#include <cctype>
#include <iostream>
#include <limits>
#include <string>

// --- SUSBoard ---

SUSBoard::SUSBoard()
    : bgf::Board<char>(3, 3, BLANK) {
}

bool SUSBoard::is_sus_line(char a, char b, char c) const {
    return a == 'S' && b == 'U' && c == 'S';
}

// Count how many S-U-S sequences were completed by placing a letter at (x, y)
int SUSBoard::count_new_sus(int x, int y) const {
    int gained = 0;

    if (is_sus_line(board[x][0], board[x][1], board[x][2])) {
        ++gained;
    }
    if (is_sus_line(board[0][y], board[1][y], board[2][y])) {
        ++gained;
    }
    if (x == y && is_sus_line(board[0][0], board[1][1], board[2][2])) {
        ++gained;
    }
    if (x + y == 2 && is_sus_line(board[0][2], board[1][1], board[2][0])) {
        ++gained;
    }

    return gained;
}

bool SUSBoard::update_board(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    char sym = static_cast<char>(std::toupper(static_cast<unsigned char>(move.get_symbol())));

    if (!in_bounds(x, y) || board[x][y] != BLANK) {
        return false;
    }
    if (sym != 'S' && sym != 'U') {
        return false;
    }

    board[x][y] = sym;
    ++n_moves;

    int gained = count_new_sus(x, y);
    if (sym == 'S') {
        score_s += gained;
    } else {
        score_u += gained;
    }

    return true;
}

int SUSBoard::get_score(char symbol) const {
    char s = static_cast<char>(std::toupper(static_cast<unsigned char>(symbol)));
    return (s == 'S') ? score_s : score_u;
}

// Game ends only when all 9 cells are filled
bool SUSBoard::is_win(const bgf::Player<char>& player) const {
    if (n_moves < 9) return false;
    char s = player.get_symbol();
    char opp = (s == 'S') ? 'U' : 'S';
    return get_score(s) > get_score(opp);
}

// Needed so GameEngine declares Player 2 the winner if Player 1 has fewer points on move 9
bool SUSBoard::is_lose(const bgf::Player<char>& player) const {
    if (n_moves < 9) return false;
    char s = player.get_symbol();
    char opp = (s == 'S') ? 'U' : 'S';
    return get_score(s) < get_score(opp);
}

bool SUSBoard::is_draw(const bgf::Player<char>& player) const {
    if (n_moves < 9) return false;
    char s = player.get_symbol();
    char opp = (s == 'S') ? 'U' : 'S';
    return get_score(s) == get_score(opp);
}

std::vector<bgf::Move<char>> SUSBoard::get_valid_moves(char symbol) const {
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

// --- SUSConsoleUI ---

SUSConsoleUI::SUSConsoleUI()
    : bgf::ConsoleUI<char>(2) {
}

std::array<std::shared_ptr<bgf::Player<char>>, 2> SUSConsoleUI::setup_players() {
    auto create_player = [this](const std::string& label, char symbol) -> std::shared_ptr<bgf::Player<char>> {
        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);

        if (type == bgf::PlayerType::RANDOM || type == bgf::PlayerType::AI) {
            if (type == bgf::PlayerType::AI) {
                display_message("Smart AI is not implemented yet. Using Random Computer instead.");
            }
            return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);
        }

        return std::make_shared<bgf::Player<char>>(name, symbol, bgf::PlayerType::HUMAN);
    };

    char p1_sym = 'S';
    std::cout << "Choose Player 1 letter (S or U): ";
    while (!(std::cin >> p1_sym) ||
           (std::toupper(static_cast<unsigned char>(p1_sym)) != 'S' &&
            std::toupper(static_cast<unsigned char>(p1_sym)) != 'U')) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid letter. Enter S or U: ";
    }
    p1_sym = static_cast<char>(std::toupper(static_cast<unsigned char>(p1_sym)));
    char p2_sym = (p1_sym == 'S') ? 'U' : 'S';

    std::string label1 = std::string("Player 1 (") + p1_sym + ")";
    std::string label2 = std::string("Player 2 (") + p2_sym + ")";

    return {
        create_player(label1, p1_sym),
        create_player(label2, p2_sym)
    };
}

std::optional<bgf::Move<char>> SUSConsoleUI::get_human_move(const bgf::Player<char>& player) {
    if (const auto* sb = dynamic_cast<const SUSBoard*>(player.get_board_ptr())) {
        std::cout << "Current Score -> S: " << sb->get_score('S')
                  << " | U: " << sb->get_score('U') << "\n";
    }

    int r, c;
    std::cout << player.get_name() << " (" << player.get_symbol()
              << "), enter row and col (0 to 2): ";

    while (!(std::cin >> r >> c) || r < 0 || r > 2 || c < 0 || c > 2) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Enter row and col between 0 and 2: ";
    }

    return bgf::Move<char>(r, c, player.get_symbol());
}