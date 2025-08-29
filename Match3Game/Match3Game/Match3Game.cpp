#include <iostream>
#include <SFML/Graphics.hpp>
#include <cstdlib>
#include <ctime>
#include "gameController.h"
#include "gameBoard.h"
#include "shapes.h"

int random = rand() % 5;
int areInScreen = 0;
sf::Vector2i click1;
sf::Vector2i click2;
bool firstClick = true;

sf::RenderWindow window(sf::VideoMode(800, 600), "Match 3 Game Menu");
gameController menu(window.getSize().x, window.getSize().y);
gameBoard board(random);

void menuController(sf::Event ev)
{
	if (ev.type == sf::Event::KeyPressed)
	{
		if (ev.key.code == sf::Keyboard::Up)
		{
			menu.MoveUp();
		}
		else if (ev.key.code == sf::Keyboard::Down)
		{
			menu.MoveDown();
		}
		else if (ev.key.code == sf::Keyboard::Return)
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
	}
}

void gameLoop()
{
	while (areInScreen == 1)
	{
		sf::Event event;
		while (window.pollEvent(event))
		{
			if (event.type == sf::Event::Closed)
				window.close();
			if(sf::Keyboard::isKeyPressed(sf::Keyboard::Escape))
			{
				areInScreen = 0;
			}
			if(sf::Mouse::isButtonPressed(sf::Mouse::Left))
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
					// Here you would add logic to swap the items at click1 and click2 positions
					// and then check for matches, clear them, and drop new items.
					board.printBoard(); // For debugging purposes
					if (board.checkMatches())
					{
						board.clearMatches();
						board.dropCells();
					}
					board.printBoard(); // For debugging purposes
				}
			}
		}
		window.clear();
		board.setBackground();
		board.displayBackground(window);
		window.display();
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
		}
		window.display();
	}
	return 0;
}