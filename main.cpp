// File: main.cpp
// Author: Youssef Khaled Hussain Alamry (ID: 20243066)
// Section: S33,s34
// Description: Console menu to run 5x5 Tic-Tac-Toe and Word Tic-Tac-Toe.

#include "BoardGame_Framework.h"
#include "FiveByFive_Game.h"
#include "WordTicTacToe_Game.h"
#include <iostream>
#include <limits>
#include <memory>

// Run Game #3: 5x5 Tic-Tac-Toe
void play_five_by_five() {
    auto ui = std::make_shared<FiveByFiveConsoleUI>();
    auto board = std::make_shared<FiveByFiveBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

// Run Game #4: Word Tic-Tac-Toe
void play_word() {
    auto ui = std::make_shared<WordConsoleUI>();
    auto board = std::make_shared<WordBoard>("dic.txt");

    if (!board->is_dictionary_loaded()) {
        std::cout << "Could not open dic.txt. Put it next to the program and try again.\n";
        return;
    }

    auto players = ui->setup_players();
    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

int main() {
    while (true) {
        std::cout << "\n==============================\n"
                  << "   FCAI Board Games Menu\n"
                  << "==============================\n"
                  << "1. 5x5 Tic-Tac-Toe (Game #3)\n"
                  << "2. Word Tic-Tac-Toe (Game #4)\n"
                  << "0. Exit\n"
                  << "Choose a game: ";

        int choice;
        if (!(std::cin >> choice)) {
            // reset cin if the user enters letters instead of a number
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            continue;
        }

        if (choice == 0) break;

        switch (choice) {
        case 1:
            play_five_by_five();
            break;
        case 2:
            play_word();
            break;
        default:
            std::cout << "Invalid choice. Try again.\n";
            break;
        }
    }

    return 0;
}
