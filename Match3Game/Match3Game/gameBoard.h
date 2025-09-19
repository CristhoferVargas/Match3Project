#pragma once
#include <iostream>
#include <cstdlib>
#include <ctime>
#include <SFML/Graphics.hpp>

#define MAX_NUMBER_OF_ITEMS 3

class GameBoard
{
private:
	int cells[8][8]; // CHECK: Evite usar numeros mágicos
	bool matches[8][8];// CHECK: usar un nombre mas descriptivo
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
	void setCell(int row, int col, int value) { cells[row][col] = value; }// CHECK: Este metodo solo se usa en la clase, debe ser privado
	void setBackground();
	void displayBackground(sf::RenderWindow& window);
	void swapCells(int row1, int col1, int row2, int col2);
	bool hasPossibleMoves();// CHECK: Función sin implementar
};

