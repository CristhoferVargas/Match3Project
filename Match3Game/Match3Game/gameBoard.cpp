#include "GameBoard.h"

GameBoard::GameBoard(int r)// CHECK: Nombre de variable poco descriptivo
{
	std::srand(static_cast<unsigned int>(std::time(0)));
	for (int i = 0; i < 8; ++i)
	{
		for (int j = 0; j < 8; ++j)
		{
			int value;
		    // CHECK: No se permite este tipo de ciclos, según las buenas practicas 
			// CHECK: Código muy anidado, máximo 3 anidaciones
			do {
				value = std::rand() % 5;
			} while (
				(j >= 2 && value == cells[i][j-1] && value == cells[i][j-2]) ||
				(i >= 2 && value == cells[i-1][j] && value == cells[i-2][j])
			);
			cells[i][j] = value;
			matches[i][j] = false;
		}
	}
	if (!font.loadFromFile("resources/fonts/panicko.ttf"))
	{
		std::cerr << "Error loading font\n";
	}
	for(int i = 0; i < MAX_NUMBER_OF_ITEMS; i++) {
		text[i].setFont(font);
		text[i].setCharacterSize(45);
		text[i].setFillColor(sf::Color::Blue);
	}}

GameBoard::~GameBoard()
{
	if (!font.loadFromFile("resources/fonts/panicko.ttf"))
	{
		// CHECK: Comentario innecesario o código muerto
		// handle error
	}
}
void GameBoard::drawText(sf::RenderWindow& window, int moves)
{
    int width = window.getSize().x;
    int height = window.getSize().y;

    text[0].setString("Puntuation: \n" + std::to_string(puntuation));
    text[0].setPosition(sf::Vector2f((width / 8) * 7 - text[0].getGlobalBounds().width / 2, (height / (MAX_NUMBER_OF_ITEMS + 1) * 1) - width / 8));

	text[1].setString("Moves left: \n" + std::to_string(moves));
	text[1].setPosition(sf::Vector2f((width / 8) * 7 - text[1].getGlobalBounds().width / 2, (height / (MAX_NUMBER_OF_ITEMS + 1) * 2) - width / 8));

	text[2].setString("Pres R to \nre-roll");
	text[2].setPosition(sf::Vector2f((width / 8) * 7 - text[2].getGlobalBounds().width / 2, (height / (MAX_NUMBER_OF_ITEMS + 1) * 3) - width / 8));;

	for(int i = 0; i < 3; i++) {
		window.draw(text[i]);
	}
}

void GameBoard::reRoll()
{
    for (int i = 0; i < 8; ++i)
    {
        for (int j = 0; j < 8; ++j)
        {
            int value;
			// CHECK: No se permite este tipo de ciclos, según las buenas practicas
			// CHECK: Código muy anidado, máximo 3 anidaciones
            do {
                value = std::rand() % 5;
            } while (
                (j >= 2 && value == cells[i][j-1] && value == cells[i][j-2]) ||
                (i >= 2 && value == cells[i-1][j] && value == cells[i-2][j])
            );
            cells[i][j] = value;
            matches[i][j] = false;
        }
    }
}

void GameBoard::printBoard()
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
bool GameBoard::checkMatches()
{
	bool foundMatch = false;
	for (int i = 0; i < 8; ++i)
	{
		for (int j = 0; j < 6; ++j)
		{
			// CHECK: Código muy anidado, máximo 3 anidaciones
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
			// CHECK: Código muy anidado, máximo 3 anidaciones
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

void GameBoard::clearMatches()
{
	for (int i = 0; i < 8; ++i)
	{
		for (int j = 0; j < 8; ++j)
		{
			// CHECK: Código muy anidado, máximo 3 anidaciones
			if (matches[i][j])
			{
				cells[i][j] = -1;
				matches[i][j] = false;
				puntuation += 10;
				std::cout << "Puntuacion: " << puntuation << std::endl;
			}
		}
	}
}

void GameBoard::dropCells()
{
	for (int j = 0; j < 8; ++j)
	{
		int emptyRow = 7;
		for (int i = 7; i >= 0; --i)
		{
			// CHECK: Código muy anidado, máximo 3 anidaciones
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
			int value;
			// CHECK: No se permite este tipo de ciclos, según las buenas practicas
			// CHECK: Código muy anidado, máximo 3 anidaciones
			do {
				value = std::rand() % 5;
			} while (
				(i <= 5 && value == cells[i+1][j] && value == cells[i+2][j]) ||
				(j >= 2 && value == cells[i][j-1] && value == cells[i][j-2])
			);
			cells[i][j] = value;
		}
	}
}

void GameBoard::setBackground()
{
	if (!backgroundTexture.loadFromFile("resources/images/inGameBackground.png"))
	{
		// handle error
	}
	backgroundSprite.setTexture(backgroundTexture);
	backgroundSprite.setScale(800.f / backgroundTexture.getSize().x, 600.f / backgroundTexture.getSize().y);
}
void GameBoard::displayBackground(sf::RenderWindow& window)
{
	window.draw(backgroundSprite);
}

void GameBoard::swapCells(int row1, int col1, int row2, int col2)
{
	int temp = cells[row1][col1];
	cells[row1][col1] = cells[row2][col2];
	cells[row2][col2] = temp;
}

bool GameBoard::hasPossibleMoves() {
	for (int i = 0; i < 8; ++i) {
		for (int j = 0; j < 8; ++j) {
			// CHECK: Código muy anidado, máximo 3 anidaciones
			// CHECK: Comentario innecesario o código muerto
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