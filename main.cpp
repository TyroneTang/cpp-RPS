#include <fmt/base.h>
#include <fmt/format.h>
#include <ios>
#include <iostream>
#include <limits>
#include <string>

import game;
import player;



void start() {
    fmt::println("Starting the Rock-Paper-Scissors game...");

    std::string p1_name {};
    std::string p2_name {};
    int max_scoring_points { 0 };

    while(p1_name.empty()) {
        fmt::println("Enter name for player 1: ");
        std::getline(std::cin, p1_name);
    }

    while(p2_name.empty()|| (p1_name == p2_name)) {
        fmt::println("Enter name for player 2: ");
        std::getline(std::cin, p2_name);
    }

    while(max_scoring_points <= 0) {
        fmt::println("Enter max scoring points: ");
        if (!(std::cin >> max_scoring_points)) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            max_scoring_points = 0;
        }
    }
    
    Player p1 = Player(p1_name);
    Player p2 = Player(p2_name);

    Game game = Game(max_scoring_points, p1, p2);

    game.start();

}




int main() {
    start();



    return 0;
}