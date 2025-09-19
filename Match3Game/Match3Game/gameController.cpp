#include "GameController.h"

GameController::GameController(float width, float height)
{
    if (!font.loadFromFile("resources/fonts/panicko.ttf"))
	{
		// CHECK: Comentario innecesario o código muerto
		// handle error
	}
	
	menu[0].setFont(font);
	menu[0].setFillColor(sf::Color::Red);
	menu[0].setString("Start Game");
	menu[0].setCharacterSize(50);
	menu[0].setPosition(sf::Vector2f(width / 2 - menu[0].getGlobalBounds().width / 2, height / (MAX_NUMBER_OF_ITEMS + 1) * 1));
	
	menu[1].setFont(font);
	menu[1].setFillColor(sf::Color::White);
	menu[1].setString("Coming Soon");
	menu[1].setCharacterSize(50);
	menu[1].setPosition(sf::Vector2f(width / 2 - menu[1].getGlobalBounds().width / 2, height / (MAX_NUMBER_OF_ITEMS + 1) * 2));

	menu[2].setFont(font);
	menu[2].setFillColor(sf::Color::White);
	menu[2].setString("Exit");
	menu[2].setCharacterSize(50);
	menu[2].setPosition(sf::Vector2f(width / 2 - menu[2].getGlobalBounds().width / 2, height / (MAX_NUMBER_OF_ITEMS + 1) * 3));
	selectedItemIndex = 0;

	lose[0].setFont(font);
	lose[0].setFillColor(sf::Color::Red);
	lose[0].setString("Game Over");
	lose[0].setCharacterSize(50);
	lose[0].setPosition(sf::Vector2f(width / 2 - lose[0].getGlobalBounds().width / 2, height / (MAX_NUMBER_OF_ITEMS + 1) * 1));

	lose[1].setFont(font);
	lose[1].setFillColor(sf::Color::White);
	lose[1].setCharacterSize(50);
	lose[1].setPosition(sf::Vector2f(width / 2 - lose[1].getGlobalBounds().width / 2 - 155, height / (MAX_NUMBER_OF_ITEMS + 1) * 2));

	lose[2].setFont(font);
	lose[2].setFillColor(sf::Color::White);
	lose[2].setString("Press ESC to return to menu");
	lose[2].setCharacterSize(50);
	lose[2].setPosition(sf::Vector2f(width / 2 - lose[2].getGlobalBounds().width / 2, height / (MAX_NUMBER_OF_ITEMS + 1) * 3));
}
GameController::~GameController()
{
}
void GameController::drawTittleScreen(sf::RenderWindow &window)
{
	for (int i = 0; i < MAX_NUMBER_OF_ITEMS; i++)
	{
		window.draw(menu[i]);
	}

}

void GameController::drawLoseScreen(sf::RenderWindow& window, int puntuation)
{
	lose[1].setString("Final puntuation: " + std::to_string(puntuation));
	for (int i = 0; i < MAX_NUMBER_OF_ITEMS; i++)
	{
		window.draw(lose[i]);
	}
}

void GameController::MoveUp()
{
	if (selectedItemIndex - 1 >= 0)
	{
		menu[selectedItemIndex].setFillColor(sf::Color::White);
		selectedItemIndex--;
		menu[selectedItemIndex].setFillColor(sf::Color::Red);
	}
}
void GameController::MoveDown()
{
	if (selectedItemIndex + 1 < MAX_NUMBER_OF_ITEMS)
	{
		menu[selectedItemIndex].setFillColor(sf::Color::White);
		selectedItemIndex++;
		menu[selectedItemIndex].setFillColor(sf::Color::Red);
	}
}

void GameController::setBackground()
{
	backgroundTexture.loadFromFile("resources/images/menuBackground.png");
	backgroundSprite.setTexture(backgroundTexture);
	backgroundSprite.setPosition(0, 0);
}

void GameController::displayBackground(sf::RenderWindow& window)
{
	window.draw(backgroundSprite);
}