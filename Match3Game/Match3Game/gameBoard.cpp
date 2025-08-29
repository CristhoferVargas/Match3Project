#include "gameBoard.h"

gameBoard::gameBoard(int r)
{
	std::srand(static_cast<unsigned int>(std::time(0)));
	for (int i = 0; i < 8; ++i)
	{
		for (int j = 0; j < 8; ++j)
		{
			cells[i][j] = std::rand() % 5; // Assuming 5 different types of items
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
	// Check horizontal matches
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
	// Check vertical matches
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
				cells[i][j] = -1; // Mark matched cells as -1 (empty)
				matches[i][j] = false; // Reset match status
			}
		}
	}
}

void gameBoard::dropCells()
{
	for (int j = 0; j < 8; ++j)
	{
		int emptyRow = 7; // Start from the bottom of the column
		for (int i = 7; i >= 0; --i)
		{
			if (cells[i][j] != -1) // If the cell is not empty
			{
				cells[emptyRow][j] = cells[i][j]; // Move the cell down
				if (emptyRow != i)
				{
					cells[i][j] = -1; // Mark the original cell as empty
				}
				emptyRow--; // Move to the next empty row above
			}
		}
		// Fill remaining empty cells at the top with new random values
		for (int i = emptyRow; i >= 0; --i)
		{
			cells[i][j] = std::rand() % 5; // Assuming 5 different types of items
		}
	}
}

void gameBoard::setBackground()
{
	if (!backgroundTexture.loadFromFile("inGameBackground.png"))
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