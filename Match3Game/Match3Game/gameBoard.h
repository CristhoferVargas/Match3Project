#pragma once
#include <SFML/Graphics.hpp>
#include <vector>
#include "Shapes.h"

class GameBoard
{
public:
    static constexpr int EMPTY = -1;
    static constexpr int MAX_NUMBER_OF_ITEMS = 3;

    struct FallingPiece {
        int type = -1;
        int col = 0;
        int rowFrom = 0;
        int rowTo = 0;
        float yAnim = 0.f;
        bool active = false;
    };

    GameBoard(int r);
    ~GameBoard();

    void drawText(sf::RenderWindow& window, int moves);
    void reRoll();
    void printBoard();

    bool checkMatches();
    void clearMatches();
    void dropCells();

    void setBackground();
    void displayBackground(sf::RenderWindow& window);

    void swapCells(int row1, int col1, int row2, int col2);
    bool hasPossibleMoves();

    void drawFalling(Shapes& shapeManager, sf::RenderWindow& window);
    void updateFalling(float deltaTime);
    void startFalling(int col, int rowFrom, int rowTo, int type);
    void updateFallingCells(int row, int col);
    bool isPieceFalling(int x, int y) const;
    bool isAnyPieceFalling() const;

    void startTimer(int seconds);
    void resetTimer();
    void stopTimer();
    void setTimerEnabled(bool enabled);
    bool isTimerActive() const;
    bool isTimeUp() const;
    sf::Time getElapsedTime();
    void drawTime(sf::RenderWindow& window);
    void addTime(float seconds);

    void setScoreToAchieve(int score);
    void setMovesLimit(int moves);

    int getCell(int r, int c) const { return cells[r][c]; }
    bool getMatches(int r, int c) const { return matches[r][c]; }
    void setMatch(int r, int c, bool v) { matches[r][c] = v; }
    void setCell(int r, int c, int v) { cells[r][c] = v; }
    int getPuntuation() const { return puntuation; }
    void setPuntuation(int v) { puntuation = v; }

    void dampenCombos();
    bool formsMatchAt(int r, int c) const;

private:
    int cells[8][8]{};
    bool matches[8][8]{};
    bool spawned[8][8]{};

    int scoreToAchieve;
    int movesLimit;
    int puntuation;

    sf::Texture backgroundTexture;
    sf::Sprite backgroundSprite;

    std::vector<FallingPiece> fallingPieces;

    sf::Font font;
    sf::Text text[MAX_NUMBER_OF_ITEMS];
    sf::Text timeText;

    sf::Clock timer;
    sf::Time timeLimit;
    sf::Time remainingTime;
    bool timerActive;
    bool timerConfigured;
};

