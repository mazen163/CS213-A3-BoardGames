// File: FiveByFive_Game.cpp
// Author: Youssef Khaled Hussain Alamry (ID: 20243066)
// Section: S33, S34
// Description: Implementation of 5x5 Tic-Tac-Toe rules (scoring by 3-in-a-row count).

#include "FiveByFive_Game.h"
#include <iostream>
#include <limits>
#include <string>

// --- FiveByFiveBoard ---

FiveByFiveBoard::FiveByFiveBoard()
    : bgf::Board<char>(5, 5, BLANK) {
}

// Slide a window of 3 cells in 4 directions: right, down, diagonal, anti-diagonal
int FiveByFiveBoard::count_triples(char s) const {
    static const int dirs[4][2] = { {0, 1}, {1, 0}, {1, 1}, {1, -1} };
    int count = 0;

    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < columns; ++j) {
            for (const auto& d : dirs) {
                int end_x = i + 2 * d[0];
                int end_y = j + 2 * d[1];
                if (!in_bounds(end_x, end_y)) continue;

                if (board[i][j] == s &&
                    board[i + d[0]][j + d[1]] == s &&
                    board[end_x][end_y] == s) {
                    ++count;
                }
            }
        }
    }
    return count;
}

bool FiveByFiveBoard::update_board(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();

    if (n_moves >= MAX_MOVES || !in_bounds(x, y) || board[x][y] != BLANK) {
        return false;
    }

    board[x][y] = move.get_symbol();
    ++n_moves;
    return true;
}

// The game is decided only after all 24 moves are played
bool FiveByFiveBoard::is_win(const bgf::Player<char>& player) const {
    if (n_moves < MAX_MOVES) return false;
    char me = player.get_symbol();
    return count_triples(me) > count_triples(opponent_of(me));
}

bool FiveByFiveBoard::is_lose(const bgf::Player<char>& player) const {
    if (n_moves < MAX_MOVES) return false;
    char me = player.get_symbol();
    return count_triples(me) < count_triples(opponent_of(me));
}

bool FiveByFiveBoard::is_draw(const bgf::Player<char>& player) const {
    if (n_moves < MAX_MOVES) return false;
    char me = player.get_symbol();
    return count_triples(me) == count_triples(opponent_of(me));
}

// Return all empty cells so RandomPlayer can pick a valid move
std::vector<bgf::Move<char>> FiveByFiveBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;
    if (n_moves >= MAX_MOVES) return moves;

    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < columns; ++j) {
            if (board[i][j] == BLANK) {
                moves.emplace_back(i, j, symbol);
            }
        }
    }
    return moves;
}

// --- FiveByFiveConsoleUI ---

FiveByFiveConsoleUI::FiveByFiveConsoleUI()
    : bgf::ConsoleUI<char>(2) {
}

std::array<std::shared_ptr<bgf::Player<char>>, 2> FiveByFiveConsoleUI::setup_players() {
    auto create_player = [this](const std::string& label, char symbol) -> std::shared_ptr<bgf::Player<char>> {
        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);

        if (type == bgf::PlayerType::RANDOM || type == bgf::PlayerType::AI) {
            // Only Human and Random Computer are required for this game
            if (type == bgf::PlayerType::AI) {
                display_message("Smart AI is not implemented. Using Random Computer instead.");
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

std::optional<bgf::Move<char>> FiveByFiveConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int r, c;
    std::cout << "\n" << player.get_name() << " (" << player.get_symbol()
              << "), enter row and col (0 to 4): ";

    // Keep asking until valid integers inside 0..4 are entered
    while (!(std::cin >> r >> c) || r < 0 || r > 4 || c < 0 || c > 4) {
        if (std::cin.eof()) return std::nullopt;
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Enter row and col between 0 and 4: ";
    }

    return bgf::Move<char>(r, c, player.get_symbol());
}