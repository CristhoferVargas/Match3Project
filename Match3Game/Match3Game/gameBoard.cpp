#include "gameBoard.h"

gameBoard::gameBoard(int r)
{
	std::srand(static_cast<unsigned int>(std::time(0)));
	for (int i = 0; i < 8; ++i)
	{
		for (int j = 0; j < 8; ++j)
		{
			cells[i][j] = std::rand() % 5;
			matches[i][j] = false;
		}
	}
}

gameBoard::~gameBoard()
{
}

void gameBoard::printBoard()
{
	for (int i = 0; i < 8; ++i)
	{
		for (int j = 0; j < 8; ++j)
		{
			std::cout << cells[i][j] << " ";
		}
		std::cout << std::endl;
	}
}
bool gameBoard::checkMatches()
{
	bool foundMatch = false;
	for (int i = 0; i < 8; ++i)
	{
		for (int j = 0; j < 6; ++j)
		{
			if (cells[i][j] == cells[i][j + 1] && cells[i][j] == cells[i][j + 2])
			{
				foundMatch = true;
				matches[i][j] = matches[i][j + 1] = matches[i][j + 2] = true;
				int k = j + 3;
				while (k < 8 && cells[i][k] == cells[i][j])
				{
					matches[i][k] = true;
					k++;
				}
			}
		}
	}
	for (int j = 0; j < 8; ++j)
	{
		for (int i = 0; i < 6; ++i)
		{
			if (cells[i][j] == cells[i + 1][j] && cells[i][j] == cells[i + 2][j])
			{
				foundMatch = true;
				matches[i][j] = matches[i + 1][j] = matches[i + 2][j] = true;
				int k = i + 3;
				while (k < 8 && cells[k][j] == cells[i][j])
				{
					matches[k][j] = true;
					k++;
				}
			}
		}
	}
	return foundMatch;
}

void gameBoard::clearMatches()
{
	for (int i = 0; i < 8; ++i)
	{
		for (int j = 0; j < 8; ++j)
		{
			if (matches[i][j])
			{
				cells[i][j] = -1;
				matches[i][j] = false;
			}
		}
	}
}

void gameBoard::dropCells()
{
	for (int j = 0; j < 8; ++j)
	{
		int emptyRow = 7;
		for (int i = 7; i >= 0; --i)
		{
			if (cells[i][j] != -1)
			{
				cells[emptyRow][j] = cells[i][j];
				if (emptyRow != i)
				{
					cells[i][j] = -1;
				}
				emptyRow--;
			}
		}
		for (int i = emptyRow; i >= 0; --i)
		{
			cells[i][j] = std::rand() % 5;
		}
	}
}

void gameBoard::setBackground()
{
	if (!backgroundTexture.loadFromFile("resources/images/inGameBackground.png"))
	{
		// handle error
	}
	backgroundSprite.setTexture(backgroundTexture);
	backgroundSprite.setScale(800.f / backgroundTexture.getSize().x, 600.f / backgroundTexture.getSize().y);
}
void gameBoard::displayBackground(sf::RenderWindow& window)
{
	window.draw(backgroundSprite);
}

void gameBoard::swapCells(int row1, int col1, int row2, int col2)
{
	int temp = cells[row1][col1];
	cells[row1][col1] = cells[row2][col2];
	cells[row2][col2] = temp;
}

bool gameBoard::hasPossibleMoves() {
	for (int i = 0; i < 8; ++i) {
		for (int j = 0; j < 8; ++j) {
			// Intenta swap con derecha
			if (j < 7) {
				swapCells(i, j, i, j + 1);
				if (checkMatches()) {
					swapCells(i, j, i, j + 1);
					return true;
				}
				swapCells(i, j, i, j + 1);
			}
			// Intenta swap con abajo
			if (i < 7) {
				swapCells(i, j, i + 1, j);
				if (checkMatches()) {
					swapCells(i, j, i + 1, j);
					return true;
				}
				swapCells(i, j, i + 1, j);
			}
		}
	}
	return false;
}