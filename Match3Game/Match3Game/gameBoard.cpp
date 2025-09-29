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

void GameBoard::dropCells() {
	for (int col = 0; col < 8; ++col) {
		struct Item { int type; int rowFrom; };
		std::vector<Item> items;
		for (int r = 7; r >= 0; --r) {
			if (cells[r][col] != -1) {
				items.push_back({ cells[r][col], r });
			}
		}

		int writeRow = 7;
		for (const auto& it : items) {
			if (it.rowFrom == writeRow) {
			}
			else {
				startFalling(col, it.rowFrom, writeRow, it.type);
				cells[it.rowFrom][col] = -1;
			}
			--writeRow;
		}

		int holes = writeRow + 1;
		for (int k = 0; k < holes; ++k) {
			int type = rand() % 5;
			int rowFrom = -1 - k;
			int rowTo = holes - 1 - k;
			startFalling(col, rowFrom, rowTo, type);
		}
	}
}



void GameBoard::setBackground()
{
	if (!backgroundTexture.loadFromFile("resources/images/inGameBackground.png"))
	{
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
			if (j < 7) {
				swapCells(i, j, i, j + 1);
				if (checkMatches()) {
					swapCells(i, j, i, j + 1);
					return true;
				}
				swapCells(i, j, i, j + 1);
			}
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

void GameBoard::drawFalling(Shapes& shapeManager, sf::RenderWindow& window) {
	for (size_t i = 0; i < fallingPieces.size(); ++i) {
		const FallingPiece& fp = fallingPieces[i];
		if (fp.active) {
			shapeManager.drawShape(window, fp.type, fp.col * 75, static_cast<int>(fp.yAnim),
				255, sf::Vector2i(-1, -1), 0.f);
		}
	}
}

void GameBoard::updateFallingCells(int row, int col) {
	if (cells[row][col] == EMPTY) return;

	int destRow = row;
	for (int i = row + 1; i < 8; ++i) {
		if (cells[i][col] == EMPTY) destRow = i;
		else break;
	}

	if (destRow > row) {
		startFalling(col, row, destRow, cells[row][col]);
		cells[row][col] = EMPTY;
	}
}

void GameBoard::startFalling(int col, int rowFrom, int rowTo, int type) {
	FallingPiece fp;
	fp.type = type;
	fp.col = col;
	fp.rowFrom = rowFrom;
	fp.rowTo = rowTo;
	fp.yAnim = rowFrom * 75.f;
	fp.active = true;
	fallingPieces.push_back(fp);
}

void GameBoard::updateFalling(float deltaTime) {
	const float fallSpeed = 400.f;

	for (auto& fp : fallingPieces) {
		if (!fp.active) continue;

		const float targetY = fp.rowTo * 75.f;
		fp.yAnim += fallSpeed * deltaTime;

		if (fp.yAnim >= targetY) {
			fp.yAnim = targetY;

			cells[fp.rowTo][fp.col] = fp.type;
			fp.active = false;
		}
	}

	fallingPieces.erase(
		std::remove_if(fallingPieces.begin(), fallingPieces.end(),
			[](const FallingPiece& fp) { return !fp.active; }),
		fallingPieces.end()
	);
}

bool GameBoard::isPieceFalling(int x, int y) const {
	for (const auto& fp : fallingPieces) {
		if (fp.active && fp.col == x && fp.rowTo == y) return true;
	}
	return false;
}

bool GameBoard::isAnyPieceFalling() const {
	for (const auto& fp : fallingPieces)
		if (fp.active) return true;
	return false;
}