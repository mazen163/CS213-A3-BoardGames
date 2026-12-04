// File: main.cpp
// Author: Mazen Mohamed Mostafa Abdel Megeed (ID: 20240450) - Section: S33, S34
// Description: Unified console menu to run Classic X-O, Memory, and Infinity Tic-Tac-Toe.

#include "BoardGame_Framework.h"
#include "XO_Game.h"
#include "Memory_Game.h"
#include "Infinity_Game.h"
#include <iostream>
#include <limits>
#include <memory>

void play_xo() {
    auto ui = std::make_shared<XOConsoleUI>();
    auto board = std::make_shared<XOBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void play_memory() {
    std::cout << "\n--- Memory Tic-Tac-Toe ---\n"
              << "Marks are hidden as '#' after placement. Remember positions to get 3 in a row!\n";
    auto ui = std::make_shared<MemoryConsoleUI>();
    auto board = std::make_shared<MemoryBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void play_infinity() {
    std::cout << "\n--- Infinity Tic-Tac-Toe ---\n"
              << "After 6 moves, the oldest mark vanishes on each turn. No draws!\n";
    auto ui = std::make_shared<InfinityConsoleUI>();
    auto board = std::make_shared<InfinityBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

int main() {
    while (true) {
        std::cout << "\n=================================\n"
                  << "      FCAI Board Games Menu\n"
                  << "=================================\n"
                  << "1. Classic X-O (3x3)\n"
                  << "2. Memory Tic-Tac-Toe (Group #13)\n"
                  << "3. Infinity Tic-Tac-Toe (Group #11)\n"
                  << "0. Exit\n"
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
            play_xo();
            break;
        case 2:
            play_memory();
            break;
        case 3:
            play_infinity();
            break;
        default:
            std::cout << "Invalid choice. Try again.\n";
            break;
        }
    }
    return 0;
}