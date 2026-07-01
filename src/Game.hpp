#ifndef GAME_HPP
#define GAME_HPP

#include <vector>
#include <string>
#include <thread>
#include <atomic>
#include <mutex>
#include <chrono>
#include <termios.h>
#include <unistd.h>
#include <fcntl.h>
#include "Snake.hpp"
#include "Food.hpp"
#include "Board.hpp"
#include "Score.hpp"

// Constants (now in Snake.hpp)
const int INITIAL_SPEED = 150;

// Direction enum
enum class Direction { UP, DOWN, LEFT, RIGHT, NONE };

class Game {
private:
    Snake snake;
    Food food;
    Board board;
    Score score;
    
    Direction direction;
    Direction nextDirection;
    int speed;
    bool gameOver;
    bool paused;
    bool running;
    
    std::atomic<bool> inputReady;
    std::mutex inputMutex;
    std::thread inputThread;

    void inputLoop();
    int getKeyPress() const;
    void generateFood();
    bool checkCollision(const Position& pos);
    void moveSnake();
    void updateBoard();
    void render() const;
    void renderBoard() const;
    void renderUI() const;
    void renderGameOver() const;
    void renderPause() const;
    void clearScreen() const;
    void saveHighScore();
    void loadHighScore();

public:
    Game();
    ~Game();
    void run();
    void pause();
    void resume();
    void stop();
    void reset();
    int getScore() const { return score.getValue(); }
    int getHighScore() const { return score.getHighScore(); }
    bool isGameOver() const { return gameOver; }
    bool isPaused() const { return paused; }
};

#endif // GAME_HPP