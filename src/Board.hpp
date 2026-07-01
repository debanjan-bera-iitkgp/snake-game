#ifndef BOARD_HPP
#define BOARD_HPP

#include <vector>
#include "Position.hpp"
#include "Snake.hpp"  // For BOARD_WIDTH and BOARD_HEIGHT

// Constants
const char SNAKE_HEAD = 'O';
const char SNAKE_BODY = 'o';
const char FOOD = '*';
const char EMPTY = ' ';
const char WALL = '#';

class Board {
private:
    std::vector<std::vector<char>> grid;

public:
    Board();
    void clear();
    void setSnake(const std::vector<Position>& snake);
    void setFood(int x, int y);
    char getCell(int x, int y) const;
    void render() const;
};

#endif // BOARD_HPP