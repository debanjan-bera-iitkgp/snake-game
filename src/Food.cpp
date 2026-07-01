#include "Food.hpp"
#include <cstdlib>

Food::Food() : active(false) {
    reset();
}

void Food::setPosition(int x, int y) {
    position.x = x;
    position.y = y;
    active = true;
}

void Food::reset() {
    position.x = -1;
    position.y = -1;
    active = false;
}