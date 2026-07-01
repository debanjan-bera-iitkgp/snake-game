#include "Score.hpp"

Score::Score() : value(0), highScore(0) {}

void Score::add(int points) {
    value += points;
    if (value > highScore) {
        highScore = value;
    }
}

void Score::reset() {
    value = 0;
}