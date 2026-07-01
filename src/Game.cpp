#include "Game.hpp"
#include <iostream>
#include <cstdlib>
#include <ctime>
#include <fstream>
#include <sstream>

// ============================================
// Constructor
// ============================================
Game::Game()
    : direction(Direction::RIGHT),
      nextDirection(Direction::RIGHT),
      speed(INITIAL_SPEED),
      gameOver(false),
      paused(false),
      running(false) {
    
    srand(static_cast<unsigned>(time(nullptr)));
    loadHighScore();
    reset();
}

// ============================================
// Destructor
// ============================================
Game::~Game() {
    stop();
    if (inputThread.joinable()) {
        inputThread.join();
    }
}

// ============================================
// Reset
// ============================================
void Game::reset() {
    snake = Snake();
    food = Food();
    board = Board();
    
    direction = Direction::RIGHT;
    nextDirection = Direction::RIGHT;
    score = Score();
    speed = INITIAL_SPEED;
    gameOver = false;
    paused = false;
    
    generateFood();
    updateBoard();
}

// ============================================
// Generate Food
// ============================================
void Game::generateFood() {
    bool placed = false;
    int attempts = 0;
    
    while (!placed && attempts < 1000) {
        int x = rand() % BOARD_WIDTH;
        int y = rand() % BOARD_HEIGHT;
        
        if (!snake.isOnSnake(x, y)) {
            food.setPosition(x, y);
            placed = true;
        }
        attempts++;
    }
}

// ============================================
// Check Collision
// ============================================
bool Game::checkCollision(const Position& pos) {
    // Wall collision
    if (pos.x < 0 || pos.x >= BOARD_WIDTH || 
        pos.y < 0 || pos.y >= BOARD_HEIGHT) {
        return true;
    }
    
    // Self collision
    return snake.isOnSnake(pos.x, pos.y);
}

// ============================================
// Move Snake
// ============================================
void Game::moveSnake() {
    direction = nextDirection;
    Position newHead = snake.getHead();
    
    switch (direction) {
        case Direction::UP:    newHead.y--; break;
        case Direction::DOWN:  newHead.y++; break;
        case Direction::LEFT:  newHead.x--; break;
        case Direction::RIGHT: newHead.x++; break;
        case Direction::NONE:  break;
    }
    
    if (checkCollision(newHead)) {
        gameOver = true;
        saveHighScore();
        return;
    }
    
    bool ateFood = (newHead.x == food.getX() && newHead.y == food.getY());
    
    if (ateFood) {
        snake.grow(newHead);
        score.add(10);
        if (score.getValue() > score.getHighScore()) {
            score.setHighScore(score.getValue());
        }
        generateFood();
        
        if (speed > 50) {
            speed -= 2;
        }
    } else {
        snake.move(newHead);
    }
    
    updateBoard();
}

// ============================================
// Update Board
// ============================================
void Game::updateBoard() {
    board.clear();
    board.setFood(food.getX(), food.getY());
    board.setSnake(snake.getBody());
}

// ============================================
// Render
// ============================================
void Game::render() const {
    clearScreen();
    
    if (gameOver) {
        renderGameOver();
        return;
    }
    
    if (paused) {
        renderPause();
        return;
    }
    
    renderBoard();
    renderUI();
}

// ============================================
// Render Board
// ============================================
void Game::renderBoard() const {
    std::cout << "+";
    for (int i = 0; i < BOARD_WIDTH * 2 + 1; ++i) {
        std::cout << "-";
    }
    std::cout << "+\n";
    
    for (int y = 0; y < BOARD_HEIGHT; ++y) {
        std::cout << "| ";
        for (int x = 0; x < BOARD_WIDTH; ++x) {
            std::cout << board.getCell(x, y) << " ";
        }
        std::cout << "|\n";
    }
    
    std::cout << "+";
    for (int i = 0; i < BOARD_WIDTH * 2 + 1; ++i) {
        std::cout << "-";
    }
    std::cout << "+\n";
}

// ============================================
// Render UI
// ============================================
void Game::renderUI() const {
    std::cout << "\n";
    std::cout << "  Score: " << score.getValue() 
              << "  |  High Score: " << score.getHighScore()
              << "  |  Speed: " << (200 - speed) / 10 + 1 << "\n";
    std::cout << "\n  W/A/S/D = Move  |  P = Pause  |  Q = Quit\n";
}

// ============================================
// Render Game Over
// ============================================
void Game::renderGameOver() const {
    std::cout << "\n\n";
    std::cout << "   ==============================\n";
    std::cout << "          GAME OVER!\n";
    std::cout << "   ==============================\n";
    std::cout << "\n";
    std::cout << "      Final Score: " << score.getValue() << "\n";
    std::cout << "      High Score: " << score.getHighScore() << "\n";
    std::cout << "\n";
    std::cout << "   ==============================\n";
    std::cout << "\n";
    std::cout << "   Press R to restart, Q to quit\n";
}

// ============================================
// Render Pause
// ============================================
void Game::renderPause() const {
    std::cout << "\n\n";
    std::cout << "   ==============================\n";
    std::cout << "          PAUSED\n";
    std::cout << "   ==============================\n";
    std::cout << "\n";
    std::cout << "      Press P to resume\n";
}

// ============================================
// Clear Screen
// ============================================
void Game::clearScreen() const {
    std::cout << "\033[2J\033[1;1H";
}

// ============================================
// Get Key Press (Linux)
// ============================================
int Game::getKeyPress() const {
    struct termios oldt, newt;
    int ch;
    int oldf;
    
    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    oldf = fcntl(STDIN_FILENO, F_GETFL, 0);
    fcntl(STDIN_FILENO, F_SETFL, oldf | O_NONBLOCK);
    
    ch = getchar();
    
    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    fcntl(STDIN_FILENO, F_SETFL, oldf);
    
    if (ch != EOF) {
        return ch;
    }
    return -1;
}

// ============================================
// Input Loop
// ============================================
void Game::inputLoop() {
    while (running) {
        int key = getKeyPress();
        
        if (key != -1) {
            switch (key) {
                case 'w': case 'W':
                    if (direction != Direction::DOWN && !paused) {
                        nextDirection = Direction::UP;
                    }
                    break;
                case 's': case 'S':
                    if (direction != Direction::UP && !paused) {
                        nextDirection = Direction::DOWN;
                    }
                    break;
                case 'a': case 'A':
                    if (direction != Direction::RIGHT && !paused) {
                        nextDirection = Direction::LEFT;
                    }
                    break;
                case 'd': case 'D':
                    if (direction != Direction::LEFT && !paused) {
                        nextDirection = Direction::RIGHT;
                    }
                    break;
                case 'p': case 'P':
                    if (!gameOver) {
                        paused = !paused;
                    }
                    break;
                case 'r': case 'R':
                    if (gameOver) {
                        reset();
                        render();
                    }
                    break;
                case 'q': case 'Q':
                    running = false;
                    break;
            }
        }
        
        std::this_thread::sleep_for(std::chrono::milliseconds(20));
    }
}

// ============================================
// Save High Score
// ============================================
void Game::saveHighScore() {
    std::ofstream file("highscore.txt");
    if (file.is_open()) {
        file << score.getHighScore();
        file.close();
    }
}

// ============================================
// Load High Score
// ============================================
void Game::loadHighScore() {
    std::ifstream file("highscore.txt");
    if (file.is_open()) {
        int hs;
        file >> hs;
        score.setHighScore(hs);
        file.close();
    } else {
        score.setHighScore(0);
    }
}

// ============================================
// Run
// ============================================
void Game::run() {
    running = true;
    inputThread = std::thread(&Game::inputLoop, this);
    
    render();
    
    while (running && !gameOver) {
        auto start = std::chrono::steady_clock::now();
        
        if (!paused) {
            moveSnake();
            render();
        }
        
        auto end = std::chrono::steady_clock::now();
        auto elapsed = std::chrono::duration_cast<std::chrono::milliseconds>(end - start).count();
        
        if (elapsed < speed) {
            std::this_thread::sleep_for(std::chrono::milliseconds(speed - elapsed));
        }
    }
    
    // Keep input thread alive for restart
    while (running && gameOver) {
        std::this_thread::sleep_for(std::chrono::milliseconds(100));
    }
    
    if (inputThread.joinable()) {
        inputThread.join();
    }
}

// ============================================
// Stop
// ============================================
void Game::stop() {
    running = false;
}