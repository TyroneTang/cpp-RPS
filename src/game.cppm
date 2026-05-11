module;

#include <fmt/base.h>
#include <iostream>

export module game;

import player;
import types;

export class Game {
    private:
        int max_score { 5 };
        Player& player_1;
        Player& player_2;

    public:
        Game(int max_score, Player& p1, Player& p2)
        : max_score { max_score }, player_1 { p1 }, player_2 { p2 }
        {
            fmt::println("Initialized game session... with max score of {}", max_score);
        }

    int get_max_score() {
        return max_score;
    }

    void get_player_input(Player& player) {
        fmt::println("Player {}, input value: \n 1 - rock \n 2 - paper \n 3 - scissors", player.get_name());
        int input {};
        
        while (input <= 0 or input > 3) {
            if (!(std::cin >> input)) {
                std::cin.clear();
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                input = 0;
            }
        }

        if (input == 1) {
            player.set_selection(Selection::ROCK);
        }

        if (input == 2) {
            player.set_selection(Selection::PAPER);
        }

        if (input == 3) {
            player.set_selection(Selection::SCISSORS);
        }

        auto selection = to_string(*player.get_selection());

        fmt::println("Player {} has selection {}", player.get_name(), selection);

    }

    void score_allocation() {
        std::optional<Selection> p1_selection = player_1.get_selection();
        std::optional<Selection> p2_selection = player_2.get_selection();

        if (!p1_selection.has_value() || !p2_selection.has_value()) {
            fmt::println("Player 1 or 2 has no selection! retrying again!");
            return;
        }

        std::string p1_selection_str = to_string(*p1_selection);
        std::string p2_selection_str = to_string(*p2_selection);

        if (p1_selection == p2_selection) {
            fmt::println("Player 1 and Player 2 have both the same selection {}, its a tie!", p1_selection_str);
        }
        
        if (p1_selection == Selection::ROCK and p2_selection == Selection::PAPER)  {
            fmt::println("Player {} uses {} wins!, Player {} uses {}", player_2.get_name(), p2_selection_str, player_1.get_name(), p1_selection_str);
            player_2.update_score();
            return;
        }

        if (p2_selection == Selection::ROCK and p1_selection == Selection::PAPER)  {
            fmt::println("Player {} uses {} wins!, Player {} uses {}", player_1.get_name(), p1_selection_str, player_2.get_name(), p2_selection_str);
            player_1.update_score();
            return;
        }

        if (p1_selection == Selection::ROCK and p2_selection == Selection::SCISSORS)  {
            fmt::println("Player {} uses {} wins!, Player {} uses {}", player_1.get_name(), p1_selection_str, player_2.get_name(), p2_selection_str);
            player_1.update_score();
            return;
        }

        if (p2_selection == Selection::ROCK and p1_selection == Selection::SCISSORS)  {
            fmt::println("Player {} uses {} wins!, Player {} uses {}", player_2.get_name(), p2_selection_str, player_1.get_name(), p1_selection_str);
            player_2.update_score();
            return;
        }


        if (p1_selection == Selection::PAPER and p2_selection == Selection::SCISSORS)  {
            fmt::println("Player {} uses {} wins!, Player {} uses {}", player_2.get_name(), p2_selection_str, player_1.get_name(), p1_selection_str);
            player_2.update_score();
            return;
        }

        if (p2_selection == Selection::PAPER and p1_selection == Selection::SCISSORS)  {
            fmt::println("Player {} uses {} wins!, Player {} uses {}", player_1.get_name(), p1_selection_str, player_2.get_name(), p2_selection_str);
            player_1.update_score();
            return;
        }

        // reset selection

        return;
    }

    void start() {
        while (true) {
            // validate scores
            int p1_score = player_1.get_score();
            int p2_score = player_2.get_score();

            if (p1_score >= max_score || p2_score >= max_score) {
                fmt::println("Game is over!");

                if (p1_score > p2_score){
                    fmt::println("Player 1 wins with score of {}:{}", p1_score, p2_score);
                } else {
                    fmt::println("Player 2 wins with score of {}:{}", p2_score, p1_score);
                }

                return;
            }

            // input values
            get_player_input(player_1);
            get_player_input(player_2);

            // validate outcome
            score_allocation();
        }
    }
};