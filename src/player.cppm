module;

#include <fmt/base.h>
#include <string>
#include <optional>

export module player;

import types;

export class Player {
    private:
        std::string name;
        int score { 0 };
        std::optional<Selection> selection {};

    public:
        Player(std::string name)
        : name { name }
        { 
            fmt::println("initialized player {}", name);
        }

    std::string get_name() {
        return name;
    }

    int get_score() {
        fmt::println("The current win score for player: {} is {}", name, score);
        return score;
    }

    void update_score() {
        score += 1;
        fmt::println("The current win score for player: {} is now updated to {}", name, score);
    }

    std::optional<Selection> get_selection() {
        return selection;
    }

    void set_selection(Selection value) {
        selection = value;
    }

};