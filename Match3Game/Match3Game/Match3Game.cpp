#include <iostream>
#include <SFML/Graphics.hpp>
#include <cstdlib>
#include <ctime>
#include "GameController.h"
#include "GameBoard.h"
#include "Shapes.h"
#include "Music.h"

using namespace std;

int random = rand() % 5;
int areInScreen = 0;
sf::Vector2i click1;
sf::Vector2i click2;
bool firstClick = true;
int moves = 20;

sf::RenderWindow window(sf::VideoMode(800, 600), "Match 3 Game Menu");
GameController menu(window.getSize().x, window.getSize().y);
GameBoard board(random);
Shapes shapeManager;
Music musicController;

int currentMenuMusic = -1;
int currentInGameMusic = -1;
bool inGameMusicStarted = false;

void menuController(sf::Event ev)
{
	// CHECK: Lógica If muy compleja
	if (ev.type == sf::Event::KeyPressed)
	{
		if ((ev.key.code == sf::Keyboard::Up) || sf::Keyboard::isKeyPressed(sf::Keyboard::W))
		{
			menu.MoveUp();
			musicController.playSFX(1);
		}
		else if (ev.key.code == sf::Keyboard::Down || sf::Keyboard::isKeyPressed(sf::Keyboard::S))
		{
			menu.MoveDown();
			musicController.playSFX(1);
		}
		else if (ev.key.code == sf::Keyboard::Return || sf::Keyboard::isKeyPressed(sf::Keyboard::Space))
		{
			if (menu.getSelectedItemIndex() == 0)
			{
				areInScreen = 1;
				board.reRoll();
				board.setPuntuation(0);
				moves = 20;
				musicController.playSFX(0);
			}
			else if (menu.getSelectedItemIndex() == 1)
			{
			}
			else if (menu.getSelectedItemIndex() == 2)
			{
				window.close();
			}
		}
		else if (ev.key.code == sf::Keyboard::Escape)
		{
			window.close();
		}
	}
}
// CHECK: nombre escrito mal en ingles isAdjacent
// CHECK: nombre poco descriptivo a, b
bool areAdjacent(sf::Vector2i a, sf::Vector2i b) {
	int dx = abs(a.x - b.x);
	int dy = abs(a.y - b.y);
	return (dx + dy == 1);
}

void gameLoop()
{
	while (areInScreen == 1)
	{
		sf::Event event;
		while (window.pollEvent(event))
		{
			// CHECK: Código muy anidado, máximo 3 anidaciones
			if (event.type == sf::Event::Closed)
				window.close();
			if (sf::Keyboard::isKeyPressed(sf::Keyboard::Escape))
			{
				areInScreen = 0;
			}
			if (event.type == sf::Event::MouseButtonPressed && event.mouseButton.button == sf::Mouse::Left) {
				// CHECK: Lógica If muy compleja
				if (firstClick) {
					click1 = sf::Mouse::getPosition(window);
					firstClick = false;
				} else {
					click2 = sf::Mouse::getPosition(window);
					firstClick = true;
					sf::Vector2i cell1(click1.x / 75, click1.y / 75);
					sf::Vector2i cell2(click2.x / 75, click2.y / 75);
					if (areAdjacent(cell1, cell2)) {
						board.swapCells(cell1.y, cell1.x, cell2.y, cell2.x);
						if (board.checkMatches()) {
							board.clearMatches();
							board.dropCells();
						} else {
							board.swapCells(cell1.y, cell1.x, cell2.y, cell2.x);
						}
					}
					click1 = sf::Vector2i(-1, -1);
					click2 = sf::Vector2i(-1, -1);
				}
			}
			window.clear();
			board.setBackground();
			board.displayBackground(window);
			for (int i = 0; i < 8; i++)
			{
				for (int j = 0; j < 8; j++)
				{
					int shapeType = board.getCell(i, j);
					shapeManager.drawShape(window, shapeType, j * 75, i * 75);
				}
			}
			window.display();
		}
	}
}

int main()
{
	srand(time(NULL));
	shapeManager.loadShapes("resources/images/shape1.png", "resources/images/shape2.png", "resources/images/shape3.png", "resources/images/shape4.png", "resources/images/shape5.png");
	menu.setBackground();
	
	while (window.isOpen())
	{
		sf::Event event;
		while (window.pollEvent(event))
		{
			// CHECK: Código muy anidado, máximo 3 anidaciones

			if (event.type == sf::Event::Closed)
				window.close();
			if (areInScreen == 0)
			{
				menuController(event);
				if (currentMenuMusic == -1 || musicController.getMenuMusic(currentMenuMusic).getStatus() != sf::SoundSource::Status::Playing) {
					currentMenuMusic = rand() % 3;
					musicController.playMenuSound(currentMenuMusic);
				}
			}
			else if (areInScreen == 1)
			{
				// CHECK: Lógica If muy compleja
				if (moves == 0) {
					areInScreen = 2;
				}
				musicController.stopMenuSound(currentMenuMusic);
				currentMenuMusic = -1;

				if (sf::Keyboard::isKeyPressed(sf::Keyboard::R)) {
					if (moves > 0) {
						board.reRoll();
					}
				}

				if (!inGameMusicStarted) {
					currentInGameMusic = rand() % 3;
					musicController.playInGameSound(currentInGameMusic);
					inGameMusicStarted = true;
				}

				if (sf::Keyboard::isKeyPressed(sf::Keyboard::Escape)){
					areInScreen = 0;
					musicController.stopInGameSound(currentInGameMusic);
					currentInGameMusic = -1;
					inGameMusicStarted = false;
				}
				if (event.type == sf::Event::MouseButtonPressed && event.mouseButton.button == sf::Mouse::Left)
				{
					if (firstClick)
					{
						click1 = sf::Mouse::getPosition(window);
						firstClick = false;
						musicController.playSFX(2);
					}
					else
					{
						click2 = sf::Mouse::getPosition(window);
						firstClick = true;
						sf::Vector2i cell1(click1.x / 75, click1.y / 75);
						sf::Vector2i cell2(click2.x / 75, click2.y / 75);
						if (areAdjacent(cell1, cell2)) {
							board.swapCells(cell1.y, cell1.x, cell2.y, cell2.x);
							if (board.checkMatches()) {

								moves--;
								musicController.playSFX(3); // SFX 3 para el match
								board.clearMatches();
								board.dropCells();
							} else {
								board.swapCells(cell1.y, cell1.x, cell2.y, cell2.x);
								musicController.playSFX(4);
							}
						}
						else {
							musicController.playSFX(4);
						}
						click1 = sf::Vector2i(-1, -1);
						click2 = sf::Vector2i(-1, -1);
					}
				}
			}
			else if (areInScreen == 2) {
				if (sf::Keyboard::isKeyPressed(sf::Keyboard::Escape)) {
					areInScreen = 0;
					musicController.stopInGameSound(currentInGameMusic);
					currentInGameMusic = -1;
					inGameMusicStarted = false;
				}
			}
		}
		window.clear();
		if (areInScreen == 0) {
			menu.displayBackground(window);
			menu.drawTittleScreen(window);
		}
		else if (areInScreen == 1)
		{
			if (board.checkMatches())
			{
				musicController.playSFX(3);
				board.clearMatches();
				board.dropCells();
			}

			board.setBackground();
			board.displayBackground(window);
			for (int i = 0; i < 8; i++)
			{
				for (int j = 0; j < 8; j++)
				{
					int shapeType = board.getCell(i, j);
					shapeManager.drawShape(window, shapeType, j * 75, i * 75);
				}
			}
			board.drawText(window, moves);	
		}
		else if(areInScreen == 2) {
			menu.displayBackground(window);
			menu.drawLoseScreen(window, board.getPuntuation());
		}
		window.display();
	}
	return 0;
}