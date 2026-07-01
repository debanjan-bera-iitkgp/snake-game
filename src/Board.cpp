#include "Board.hpp"
#include <iostream>

Board::Board() {
    grid.resize(BOARD_HEIGHT, std::vector<char>(BOARD_WIDTH, EMPTY));
    clear();
}

void Board::clear() {
    for (int y = 0; y < BOARD_HEIGHT; ++y) {
        for (int x = 0; x < BOARD_WIDTH; ++x) {
            grid[y][x] = EMPTY;
        }
    }
}

void Board::setSnake(const std::vector<Position>& snake) {
    for (size_t i = 0; i < snake.size(); ++i) {
        char c = (i == 0) ? SNAKE_HEAD : SNAKE_BODY;
        if (snake[i].x >= 0 && snake[i].x < BOARD_WIDTH &&
            snake[i].y >= 0 && snake[i].y < BOARD_HEIGHT) {
            grid[snake[i].y][snake[i].x] = c;
        }
    }
}

void Board::setFood(int x, int y) {
    if (x >= 0 && x < BOARD_WIDTH && y >= 0 && y < BOARD_HEIGHT) {
        grid[y][x] = FOOD;
    }
}

char Board::getCell(int x, int y) const {
    if (x < 0 || x >= BOARD_WIDTH || y < 0 || y >= BOARD_HEIGHT) {
        return WALL;
    }
    return grid[y][x];
}