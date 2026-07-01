#ifndef SNAKE_HPP
#define SNAKE_HPP

#include <vector>
#include "Position.hpp"

// Constants (moved here from Game.hpp)
const int BOARD_WIDTH = 20;
const int BOARD_HEIGHT = 15;

class Snake {
private:
    std::vector<Position> body;
    bool growing;

public:
    Snake();
    void move(const Position& newHead);
    void grow(const Position& newHead);
    void reset();
    
    const std::vector<Position>& getBody() const { return body; }
    Position getHead() const { return body.empty() ? Position(0,0) : body[0]; }
    bool isOnSnake(int x, int y) const;
    int getLength() const { return body.size(); }
};

#endif // SNAKE_HPP