#include <iostream>
#include <SFML/Graphics.hpp>
#include <cstdlib>
#include <ctime>
#include "gameController.h"
#include "gameBoard.h"
#include "shapes.h"

using namespace std;

int random = rand() % 5;
int areInScreen = 0;
sf::Vector2i click1;
sf::Vector2i click2;
bool firstClick = true;

sf::RenderWindow window(sf::VideoMode(800, 600), "Match 3 Game Menu");
gameController menu(window.getSize().x, window.getSize().y);
gameBoard board(random);
shapes shapeManager;

void menuController(sf::Event ev)
{
	if (ev.type == sf::Event::KeyPressed)
	{
		if ((ev.key.code == sf::Keyboard::Up) || sf::Keyboard::isKeyPressed(sf::Keyboard::W))
		{
			menu.MoveUp();
		}
		else if (ev.key.code == sf::Keyboard::Down || sf::Keyboard::isKeyPressed(sf::Keyboard::S))
		{
			menu.MoveDown();
		}
		else if (ev.key.code == sf::Keyboard::Return || sf::Keyboard::isKeyPressed(sf::Keyboard::Space))
		{
			if (menu.getSelectedItemIndex() == 0)
			{
				areInScreen = 1;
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

void gameLoop()
{
	while (areInScreen == 1)
	{
		sf::Event event;
		while (window.pollEvent(event))
		{
			shapeManager.loadShapes("shape1.png", "shape2.png", "shape3.png", "shape4.png", "shape5.png");
			if (event.type == sf::Event::Closed)
				window.close();
			if (sf::Keyboard::isKeyPressed(sf::Keyboard::Escape))
			{
				areInScreen = 0;
			}
			if (sf::Mouse::isButtonPressed(sf::Mouse::Left))
			{
				if (firstClick)
				{
					click1 = sf::Mouse::getPosition(window);
					firstClick = false;
				}
				else
				{
					click2 = sf::Mouse::getPosition(window);
					firstClick = true;
					board.swapCells(click1.y / 75, click1.x / 75, click2.y / 75, click2.x / 75);
					click1 = sf::Vector2i(0, 0);
					click2 = sf::Vector2i(0, 0);
					if (board.checkMatches())
					{
						board.clearMatches();
						board.dropCells();
					}
					board.printBoard();
				}
			}
			window.clear();
			board.setBackground();
			board.displayBackground(window);
			window.display();
		}
	}
}

int main()
{
	srand(time(NULL));
	menu.setBackground();
	while (window.isOpen())
	{
		sf::Event event;
		while (window.pollEvent(event))
		{
			if (event.type == sf::Event::Closed)
				window.close();
			if( areInScreen == 0 )
			{
				menuController(event);
			}
			else if (areInScreen == 1)
			{
				gameLoop();
			}
		}
		window.clear();
		if (areInScreen == 0) {
			menu.displayBackground(window);
			menu.draw(window);
			for(int i = 0; i < 8; i++)
			{
				for(int j = 0; j < 8; j++)
				{
					shapeManager.drawShape(window, board.getCell(i, j), j * 75, i * 75);
				}
			}
		}
		window.display();
	}
	return 0;
}