#pragma once
#include <iostream>
#include <cstdlib>
#include <ctime>
#include <SFML/Graphics.hpp>


class gameBoard
{
public:
	gameBoard(int r);
	~gameBoard();
	void printBoard();
	bool checkMatches();
	void clearMatches();
	void dropCells();
	int getCell(int row, int col) { return cells[row][col]; }
	void setCell(int row, int col, int value) { cells[row][col] = value; }
	void setBackground();
	void displayBackground(sf::RenderWindow& window);
	void swapCells(int row1, int col1, int row2, int col2);
	bool hasPossibleMoves();
private:
	int cells[8][8];
	bool matches[8][8];
	sf::Font font;
	sf::Texture backgroundTexture;
	sf::Sprite backgroundSprite;
};

