#ifndef SCORE_HPP
#define SCORE_HPP

class Score {
private:
    int value;
    int highScore;

public:
    Score();
    void add(int points);
    void reset();
    int getValue() const { return value; }
    int getHighScore() const { return highScore; }
    void setHighScore(int hs) { highScore = hs; }
};

#endif // SCORE_HPP