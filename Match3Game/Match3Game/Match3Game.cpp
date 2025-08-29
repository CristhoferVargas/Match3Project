#include <SFML/Graphics.hpp>
#include <iostream>
#include "gameController.h"

int main()
{
	sf::RenderWindow window(sf::VideoMode(800, 600), "Match 3 Game Menu");
	gameController menu(window.getSize().x, window.getSize().y);
	menu.setBackground();
	while (window.isOpen())
	{
		sf::Event event;
		while (window.pollEvent(event))
		{
			if (event.type == sf::Event::Closed)
				window.close();
			if (event.type == sf::Event::KeyPressed)
			{
				if (event.key.code == sf::Keyboard::Up)
				{
					menu.MoveUp();
				}
				else if (event.key.code == sf::Keyboard::Down)
				{
					menu.MoveDown();
				}
				else if (event.key.code == sf::Keyboard::Return)
				{
					if(menu.getSelectedItemIndex() == 0)
					{
						std::cout << "Start Game selected" << std::endl;
						// Start the game
					}
					else if(menu.getSelectedItemIndex() == 1)
					{
						std::cout << "Options selected" << std::endl;
						// Show options
					}
					else if(menu.getSelectedItemIndex() == 2)
					{
						window.close();
					}
				}
			}
		}
		window.clear();
		menu.displayBackground(window);
		menu.draw(window);
		window.display();
	}
	return 0;
}