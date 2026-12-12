// File: main.cpp
// Author: Mazen Mohamed Mostafa Abdel Megeed (ID: 20240450)
// Section: S33, S34
// Description: Main console menu for Assignment 3 (Board Games Suite).

#include "BoardGame_Framework.h"
#include "XO_Game.h"
#include "Memory_Game.h"
#include "Infinity_Game.h"
#include "Numerical_Game.h"
#include "SUS_Game.h"
#include "FourInARow_Game.h"

// Uncomment teammates' headers once they send their files:
// #include "FiveByFive_Game.h"
// #include "Word_Game.h"
// #include "Misere_Game.h"
// #include "Diamond_Game.h"
// #include "FourByFour_Game.h"
// #include "Pyramid_Game.h"

#include <iostream>
#include <limits>
#include <memory>

// Run Classic X-O (Framework Example)
void play_classic_xo() {
    auto ui = std::make_shared<XOConsoleUI>();
    auto board = std::make_shared<XOBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

// Run Game #13: Memory Tic-Tac-Toe
void play_memory() {
    auto ui = std::make_shared<MemoryConsoleUI>();
    auto board = std::make_shared<MemoryBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

// Run Game #11: Infinity Tic-Tac-Toe
void play_infinity() {
    auto ui = std::make_shared<InfinityConsoleUI>();
    auto board = std::make_shared<InfinityBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

// Run Game #9: Numerical Tic-Tac-Toe
void play_numerical() {
    auto ui = std::make_shared<NumericalConsoleUI>();
    auto board = std::make_shared<NumericalBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

// Run Game #1: SUS
void play_sus() {
    auto ui = std::make_shared<SUSConsoleUI>();
    auto board = std::make_shared<SUSBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
    std::cout << "Final Score -> S: " << board->get_score('S')
              << " | U: " << board->get_score('U') << "\n";
}

// Run Game #2: Four-in-a-row
void play_four_in_a_row() {
    auto ui = std::make_shared<FourInARowConsoleUI>();
    auto board = std::make_shared<FourInARowBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

int main() {
    while (true) {
        std::cout << "\n====================================\n"
                  << "      FCAI Board Games Menu\n"
                  << "====================================\n"
                  << "1.  Classic X-O (Framework)\n"
                  << "2.  Memory Tic-Tac-Toe (Group #13)\n"
                  << "3.  Infinity Tic-Tac-Toe (Group #11)\n"
                  << "4.  Numerical Tic-Tac-Toe (Group #9)\n"
                  << "5.  SUS (Individual #1)\n"
                  << "6.  Four-in-a-row (Individual #2)\n"
                  // << "7.  5x5 Tic-Tac-Toe (Individual #3)\n"
                  // << "8.  Word Tic-Tac-Toe (Individual #4)\n"
                  // << "9.  Misere Tic-Tac-Toe (Individual #5)\n"
                  // << "10. Diamond Tic-Tac-Toe (Individual #6)\n"
                  // << "11. 4x4 Tic-Tac-Toe (Individual #7)\n"
                  // << "12. Pyramid Tic-Tac-Toe (Individual #8)\n"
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
        case 1:
            play_classic_xo();
            break;
        case 2:
            play_memory();
            break;
        case 3:
            play_infinity();
            break;
        case 4:
            play_numerical();
            break;
        case 5:
            play_sus();
            break;
        case 6:
            play_four_in_a_row();
            break;
        default:
            std::cout << "Invalid choice. Try again.\n";
            break;
        }
    }

    return 0;
}