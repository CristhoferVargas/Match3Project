#pragma once
#include <iostream>
#include <cstdlib>
#include <ctime>
#include <SFML/Graphics.hpp>

#define MAX_NUMBER_OF_ITEMS 3

class GameBoard
{
private:
	int cells[8][8];
	bool matches[8][8];
	sf::Font font;
	sf::Texture backgroundTexture;
	sf::Sprite backgroundSprite;
	int puntuation = 0;
	sf::Text text[MAX_NUMBER_OF_ITEMS];
public:
	GameBoard(int r);
	~GameBoard();
	void drawText(sf::RenderWindow& window, int moves);
	void printBoard();
	bool checkMatches();
	void clearMatches();
	void dropCells();
	void reRoll();
	int getPuntuation() { return puntuation; }
	void setPuntuation(int points) { puntuation = points; }
	int getCell(int row, int col) { return cells[row][col]; }
	void setCell(int row, int col, int value) { cells[row][col] = value; }
	void setBackground();
	void displayBackground(sf::RenderWindow& window);
	void swapCells(int row1, int col1, int row2, int col2);
	bool hasPossibleMoves();
};

