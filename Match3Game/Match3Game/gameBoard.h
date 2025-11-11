#pragma once
#include <iostream>
#include <cstdlib>
#include <ctime>
#include <SFML/Graphics.hpp>
#include "Shapes.h"

#define MAX_NUMBER_OF_ITEMS 3

struct FallingPiece {
    int type;
    int col;
    int rowFrom;
    int rowTo;
    float yAnim;
    bool active;
};

class GameBoard
{
private:
	int cells[8][8];
	// NOTE: Check the correct boolean variables or function names
	bool matches[8][8];
	int spawned[8][8]{};
	bool formsMatchAt(int r, int c) const;
	sf::Font font;
	sf::Texture backgroundTexture;
	sf::Sprite backgroundSprite;
	int puntuation = 0;
	sf::Text text[MAX_NUMBER_OF_ITEMS];
	std::vector<FallingPiece> fallingPieces;
	int EMPTY = -1;
	sf::Clock timer;
	sf::Time timeLimit = sf::seconds(0);
	sf::Time remainingTime = sf::seconds(0);
	// NOTE: Check the correct boolean variables or function names
	bool timerActive = false;
	bool timerConfigured = false;
	sf::Text timeText;
	int scoreToAchieve;
	int movesLimit;
public:
	GameBoard(int r);
	~GameBoard();
	void setCell(int row, int col, int value) { cells[row][col] = value; }
	void drawText(sf::RenderWindow& window, int moves);
	void printBoard();
	bool checkMatches();	
	void clearMatches();	
	void dropCells();	
	void reRoll();	
	int getPuntuation() { return puntuation; }
	void setPuntuation(int points) { puntuation = points; }
	int getCell(int row, int col) { return cells[row][col]; }
	void setBackground();
	void displayBackground(sf::RenderWindow& window);
	void swapCells(int row1, int col1, int row2, int col2);
	bool hasPossibleMoves();
	void drawFalling(Shapes& shapeManager, sf::RenderWindow& window);
	void updateFallingCells(int row, int col);
	void startFalling(int col, int rowFrom, int rowTo, int type);
	void updateFalling(float deltaTime);
	bool isPieceFalling(int x, int y) const;
	bool isAnyPieceFalling() const;
	sf::Time getElapsedTime();
	void drawTime(sf::RenderWindow& window);
	void startTimer(int seconds);
	void resetTimer();
	void stopTimer();
	void setTimerEnabled(bool enabled);
	bool isTimerActive() const;
	bool isTimeUp() const;
	void addTime(float seconds);
	void setScoreToAchieve(int score);
	void setMovesLimit(int moves);
	int getCells(int x, int y);
	// NOTE: Check the correct boolean variables or function names
	bool getMatches(int x, int y);
	void setMatch(int x, int y, bool val);
	void dampenCombos();
};

