// File: WordTicTacToe_Game.cpp
// Author: Youssef Khaled Hussain Alamry (ID: 20243066)
// Section: S33, S34
// Description: Implementation of Word Tic-Tac-Toe rules and dictionary checking.

#include "WordTicTacToe_Game.h"
#include <algorithm>
#include <cctype>
#include <fstream>
#include <iostream>
#include <limits>
#include <string>

// --- WordBoard ---

// Load only the 3-letter alphabetic words from the dictionary file (stored in uppercase)
WordBoard::WordBoard(const std::string& dictionary_path)
    : bgf::Board<char>(3, 3, BLANK) {
    std::ifstream file(dictionary_path);
    if (!file.is_open()) {
        loaded = false;
        return;
    }

    std::string word;
    while (file >> word) {
        if (word.size() != 3) continue;

        bool letters_only = std::all_of(word.begin(), word.end(),
            [](unsigned char ch) { return std::isalpha(ch) != 0; });
        if (!letters_only) continue;

        for (char& ch : word) {
            ch = static_cast<char>(std::toupper(static_cast<unsigned char>(ch)));
        }
        dictionary.insert(word);
    }
    loaded = !dictionary.empty();
}

bool WordBoard::is_word(const std::string& w) const {
    return dictionary.count(w) > 0;
}

// A line counts if it reads a valid word forwards or backwards
bool WordBoard::line_has_word(int x1, int y1, int x2, int y2, int x3, int y3) const {
    char a = board[x1][y1];
    char b = board[x2][y2];
    char c = board[x3][y3];
    if (a == BLANK || b == BLANK || c == BLANK) return false;

    std::string forward{ a, b, c };
    std::string backward{ c, b, a };
    return is_word(forward) || is_word(backward);
}

bool WordBoard::any_word_on_board() const {
    for (int i = 0; i < 3; ++i) {
        if (line_has_word(i, 0, i, 1, i, 2)) return true;   // row i
        if (line_has_word(0, i, 1, i, 2, i)) return true;   // column i
    }
    return line_has_word(0, 0, 1, 1, 2, 2) ||               // main diagonal
           line_has_word(0, 2, 1, 1, 2, 0);                 // anti-diagonal
}

bool WordBoard::update_board(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    char letter = move.get_symbol();

    if (!in_bounds(x, y) || board[x][y] != BLANK) return false;
    if (!std::isalpha(static_cast<unsigned char>(letter))) return false;

    board[x][y] = static_cast<char>(std::toupper(static_cast<unsigned char>(letter)));
    ++n_moves;

    // The player who just moved is the first player on odd move numbers
    if (winner == -1 && any_word_on_board()) {
        winner = (n_moves % 2 == 1) ? 0 : 1;
    }
    return true;
}

bool WordBoard::is_win(const bgf::Player<char>& player) const {
    if (winner == -1) return false;
    char id = (winner == 0) ? FIRST_ID : SECOND_ID;
    return player.get_symbol() == id;
}

bool WordBoard::is_draw(const bgf::Player<char>& /*player*/) const {
    return n_moves == 9 && winner == -1;
}

// Every empty cell paired with every letter A-Z (RandomPlayer picks one of them)
std::vector<bgf::Move<char>> WordBoard::get_valid_moves(char /*symbol*/) const {
    std::vector<bgf::Move<char>> moves;
    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < columns; ++j) {
            if (board[i][j] != BLANK) continue;
            for (char letter = 'A'; letter <= 'Z'; ++letter) {
                moves.emplace_back(i, j, letter);
            }
        }
    }
    return moves;
}

// --- WordConsoleUI ---

WordConsoleUI::WordConsoleUI()
    : bgf::ConsoleUI<char>(2) {
}

std::array<std::shared_ptr<bgf::Player<char>>, 2> WordConsoleUI::setup_players() {
    auto create_player = [this](const std::string& label, char id) -> std::shared_ptr<bgf::Player<char>> {
        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);

        if (type == bgf::PlayerType::RANDOM || type == bgf::PlayerType::AI) {
            // Only Human and Random Computer are required for this game
            if (type == bgf::PlayerType::AI) {
                display_message("Smart AI is not implemented. Using Random Computer instead.");
            }
            return std::make_shared<bgf::RandomPlayer<char>>(name, id);
        }

        return std::make_shared<bgf::Player<char>>(name, id, bgf::PlayerType::HUMAN);
    };

    return {
        create_player("Player 1", WordBoard::FIRST_ID),
        create_player("Player 2", WordBoard::SECOND_ID)
    };
}

std::optional<bgf::Move<char>> WordConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int r, c;
    std::string letter_token;
    std::cout << "\n" << player.get_name()
              << ", enter row, col and a letter (e.g. 1 2 A): ";

    // Keep asking until row/col are inside 0..2 and a single letter A-Z is entered
    while (!(std::cin >> r >> c >> letter_token) ||
           r < 0 || r > 2 || c < 0 || c > 2 ||
           letter_token.size() != 1 ||
           !std::isalpha(static_cast<unsigned char>(letter_token[0]))) {
        if (std::cin.eof()) return std::nullopt;
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Enter row (0-2), col (0-2) and a single letter: ";
    }

    char letter = static_cast<char>(std::toupper(static_cast<unsigned char>(letter_token[0])));
    return bgf::Move<char>(r, c, letter);
}