#ifndef FOOD_HPP
#define FOOD_HPP

#include "Position.hpp"

class Food {
private:
    Position position;
    bool active;

public:
    Food();
    void setPosition(int x, int y);
    void reset();
    bool isActive() const { return active; }
    int getX() const { return position.x; }
    int getY() const { return position.y; }
};

#endif // FOOD_HPP