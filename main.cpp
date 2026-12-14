// File: main.cpp
// Author: Mazen Mohamed Mostafa Abdel Megeed (ID: 20240450)
// Section: S33, S34
// Description: Main console menu integrating all 11 Assignment 3 board games.

#include "BoardGame_Framework.h"
#include "Memory_Game.h"
#include "Infinity_Game.h"
#include "Numerical_Game.h"
#include "SUS_Game.h"
#include "FourInARow_Game.h"
#include "FiveByFive_Game.h"
#include "WordTicTacToe_Game.h"
#include "Misere_Game.h"
#include "Diamond_Game.h"
#include "FourByFour_TTT.h"
#include "Pyramid_TTT.h"

#include <iostream>
#include <limits>
#include <memory>

// Group #13: Memory Tic-Tac-Toe
void play_memory() {
    auto ui = std::make_shared<MemoryConsoleUI>();
    auto board = std::make_shared<MemoryBoard>();
    auto players = ui->setup_players();
    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

// Group #11: Infinity Tic-Tac-Toe
void play_infinity() {
    auto ui = std::make_shared<InfinityConsoleUI>();
    auto board = std::make_shared<InfinityBoard>();
    auto players = ui->setup_players();
    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

// Group #9: Numerical Tic-Tac-Toe
void play_numerical() {
    auto ui = std::make_shared<NumericalConsoleUI>();
    auto board = std::make_shared<NumericalBoard>();
    auto players = ui->setup_players();
    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

// Individual #1: SUS
void play_sus() {
    auto ui = std::make_shared<SUSConsoleUI>();
    auto board = std::make_shared<SUSBoard>();
    auto players = ui->setup_players();
    bgf::GameEngine<char> game(board, players, ui);
    game.run();
    std::cout << "Final Score -> S: " << board->get_score('S')
              << " | U: " << board->get_score('U') << "\n";
}

// Individual #2: Four-in-a-row
void play_four_in_a_row() {
    auto ui = std::make_shared<FourInARowConsoleUI>();
    auto board = std::make_shared<FourInARowBoard>();
    auto players = ui->setup_players();
    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

// Individual #3: 5x5 Tic-Tac-Toe
void play_five_by_five() {
    auto ui = std::make_shared<FiveByFiveConsoleUI>();
    auto board = std::make_shared<FiveByFiveBoard>();
    auto players = ui->setup_players();
    bgf::GameEngine<char> game(board, players, ui);
    game.run();
    std::cout << "Final Score -> X: " << board->get_score('X')
              << " | O: " << board->get_score('O') << "\n";
}

// Individual #4: Word Tic-Tac-Toe
void play_word() {
    auto board = std::make_shared<WordBoard>("dic.txt");
    if (!board->is_dictionary_loaded()) {
        std::cout << "Error: Could not open 'dic.txt'. Put it in the same folder as the program.\n";
        return;
    }
    auto ui = std::make_shared<WordConsoleUI>();
    auto players = ui->setup_players();
    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

// Individual #5: Misere Tic-Tac-Toe
void play_misere() {
    auto ui = std::make_shared<MisereConsoleUI>();
    auto board = std::make_shared<MisereBoard>();
    auto players = ui->setup_players();
    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

// Individual #6: Diamond Tic-Tac-Toe
void play_diamond() {
    auto ui = std::make_shared<DiamondConsoleUI>();
    auto board = std::make_shared<DiamondBoard>();
    auto players = ui->setup_players();
    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

// Individual #7: 4x4 Tic-Tac-Toe
void play_four_by_four() {
    auto ui = std::make_shared<FourByFourUI>();
    auto board = std::make_shared<FourByFourBoard>();
    auto players = ui->setup_players();
    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

// Individual #8: Pyramid Tic-Tac-Toe
void play_pyramid() {
    auto ui = std::make_shared<PyramidUI>();
    auto board = std::make_shared<PyramidBoard>();
    auto players = ui->setup_players();
    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

int main() {
    while (true) {
        std::cout << "\n====================================\n"
                  << "      FCAI Board Games Menu\n"
                  << "====================================\n"
                  << "1.  Memory Tic-Tac-Toe (Group #13)\n"
                  << "2.  Infinity Tic-Tac-Toe (Group #11)\n"
                  << "3.  Numerical Tic-Tac-Toe (Group #9)\n"
                  << "4.  SUS (Individual #1)\n"
                  << "5.  Four-in-a-row (Individual #2)\n"
                  << "6.  5x5 Tic-Tac-Toe (Individual #3)\n"
                  << "7.  Word Tic-Tac-Toe (Individual #4)\n"
                  << "8.  Misere Tic-Tac-Toe (Individual #5)\n"
                  << "9.  Diamond Tic-Tac-Toe (Individual #6)\n"
                  << "10. 4x4 Tic-Tac-Toe (Individual #7)\n"
                  << "11. Pyramid Tic-Tac-Toe (Individual #8)\n"
                  << "0.  Exit\n"
                  << "Choose a game: ";

        int choice;
        if (!(std::cin >> choice)) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            continue;
        }

        if (choice == 0) break;

        switch (choice) {
        case 1:  play_memory(); break;
        case 2:  play_infinity(); break;
        case 3:  play_numerical(); break;
        case 4:  play_sus(); break;
        case 5:  play_four_in_a_row(); break;
        case 6:  play_five_by_five(); break;
        case 7:  play_word(); break;
        case 8:  play_misere(); break;
        case 9:  play_diamond(); break;
        case 10: play_four_by_four(); break;
        case 11: play_pyramid(); break;
        default:
            std::cout << "Invalid choice. Try again.\n";
            break;
        }
    }

    return 0;
}