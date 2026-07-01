#include "Snake.hpp"

Snake::Snake() {
    reset();
}

void Snake::reset() {
    body.clear();
    int startX = BOARD_WIDTH / 4;
    int startY = BOARD_HEIGHT / 2;
    
    body.push_back(Position(startX, startY));
    body.push_back(Position(startX - 1, startY));
    body.push_back(Position(startX - 2, startY));
    growing = false;
}

void Snake::move(const Position& newHead) {
    if (growing) {
        body.insert(body.begin(), newHead);
        growing = false;
    } else {
        body.insert(body.begin(), newHead);
        body.pop_back();
    }
}

void Snake::grow(const Position& newHead) {
    growing = true;
    body.insert(body.begin(), newHead);
}

bool Snake::isOnSnake(int x, int y) const {
    for (const auto& segment : body) {
        if (segment.x == x && segment.y == y) {
            return true;
        }
    }
    return false;
}