module;

#include <string>

export module types;

export enum class Selection {
    ROCK,
    PAPER,
    SCISSORS,
};

export std::string to_string(Selection s) {
    switch (s) {
        case Selection::ROCK: return "ROCK";
        case Selection::PAPER: return "PAPER";
        case Selection::SCISSORS: return "SCISSORS";
    }

    return "unknown";
}