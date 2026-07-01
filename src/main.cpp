#include "Game.hpp"
#include <iostream>

int main() {
    std::cout << "\n";
    std::cout << "   ==============================\n";
    std::cout << "         SNAKE GAME\n";
    std::cout << "   ==============================\n";
    std::cout << "\n   Controls:\n";
    std::cout << "   W/A/S/D = Move\n";
    std::cout << "   P = Pause\n";
    std::cout << "   Q = Quit\n";
    std::cout << "   R = Restart (when game over)\n";
    std::cout << "\n   Press Enter to start...\n";
    
    std::cin.get();
    
    Game game;
    game.run();
    
    std::cout << "\n   Thanks for playing!\n\n";
    
    return 0;
}