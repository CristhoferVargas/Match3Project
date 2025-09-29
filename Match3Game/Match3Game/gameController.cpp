#include "GameController.h"
#include <cmath>
#include <SFML/System.hpp>

GameController::GameController(float width, float height)
{
    if (!font.loadFromFile("resources/fonts/panicko.ttf"))
	{
	}
	
	menu[0].setFont(font);
	menu[0].setFillColor(sf::Color::White);
	menu[0].setString("Start Game");
	menu[0].setCharacterSize(50);
	menu[0].setPosition(sf::Vector2f(width / 2 - menu[0].getGlobalBounds().width / 2, height / (MAX_NUMBER_OF_ITEMS + 1) * 1));
	menuBasePositions[0] = menu[0].getPosition();

	menu[1].setFont(font);
	menu[1].setFillColor(sf::Color::White);
	menu[1].setString("Coming Soon");
	menu[1].setCharacterSize(50);
	menu[1].setPosition(sf::Vector2f(width / 2 - menu[1].getGlobalBounds().width / 2, height / (MAX_NUMBER_OF_ITEMS + 1) * 2));
	menuBasePositions[1] = menu[1].getPosition();

	menu[2].setFont(font);
	menu[2].setFillColor(sf::Color::White);
	menu[2].setString("Exit");
	menu[2].setCharacterSize(50);
	menu[2].setPosition(sf::Vector2f(width / 2 - menu[2].getGlobalBounds().width / 2, height / (MAX_NUMBER_OF_ITEMS + 1) * 3));
	menuBasePositions[2] = menu[2].getPosition();
	selectedItemIndex = 0;

	lose[0].setFont(font);
	lose[0].setFillColor(sf::Color::White);
	lose[0].setString("Game Over");
	lose[0].setCharacterSize(50);
	lose[0].setPosition(sf::Vector2f(width / 2 - lose[0].getGlobalBounds().width / 2, height / (MAX_NUMBER_OF_ITEMS + 1) * 1));

	lose[1].setFont(font);
	lose[1].setFillColor(sf::Color::White);
	lose[1].setCharacterSize(50);
	lose[1].setPosition(sf::Vector2f(width / 2 - lose[1].getGlobalBounds().width / 2 - 155, height / (MAX_NUMBER_OF_ITEMS + 1) * 2));

	lose[2].setFont(font);
	lose[2].setFillColor(sf::Color::White);
	lose[2].setString("Retry");
	lose[2].setCharacterSize(50);
	lose[2].setPosition(sf::Vector2f(width / 2 - lose[2].getGlobalBounds().width / 2, height / (MAX_NUMBER_OF_ITEMS + 1) * 3));
}
GameController::~GameController()
{
}
void GameController::drawTittleScreen(sf::RenderWindow &window)
{
    float time = clock.getElapsedTime().asSeconds();
    float amplitude = 8.0f;
    float speed = 3.0f;

    for (int i = 0; i < MAX_NUMBER_OF_ITEMS; i++)
    {
        sf::Text temp = menu[i];
        if (i == selectedItemIndex) {
            // Movimiento vertical
            sf::Vector2f basePos = menuBasePositions[i];
            temp.setPosition(basePos.x, basePos.y + std::sin(time * speed) * amplitude);

            // Efecto arcoíris
            float r = std::sin(time * 2.0f) * 127 + 128;
            float g = std::sin(time * 2.0f + 2.0f) * 127 + 128;
            float b = std::sin(time * 2.0f + 4.0f) * 127 + 128;
            temp.setFillColor(sf::Color(static_cast<sf::Uint8>(r), static_cast<sf::Uint8>(g), static_cast<sf::Uint8>(b)));

            // Borde blanco
            temp.setOutlineColor(sf::Color::White);
            temp.setOutlineThickness(3.f);
        }
        else {
            temp.setFillColor(menu[i].getFillColor());
            temp.setPosition(menuBasePositions[i]);
            temp.setOutlineThickness(0.f);
        }
        window.draw(temp);
    }
}

void GameController::drawLoseScreen(sf::RenderWindow& window, int puntuation)
{
    float time = clock.getElapsedTime().asSeconds();
    float amplitude = 8.0f;
    float speed = 3.0f;

    lose[1].setString("Final puntuation: " + std::to_string(puntuation));

    for (int i = 0; i < MAX_NUMBER_OF_ITEMS; i++)
    {
        sf::Text temp = lose[i];
        if (i == selectedItemIndex) {
            sf::Vector2f basePos = lose[i].getPosition();
            temp.setPosition(basePos.x, basePos.y + std::sin(time * speed) * amplitude);

            float r = std::sin(time * 2.0f) * 127 + 128;
            float g = std::sin(time * 2.0f + 2.0f) * 127 + 128;
            float b = std::sin(time * 2.0f + 4.0f) * 127 + 128;
            temp.setFillColor(sf::Color(static_cast<sf::Uint8>(r), static_cast<sf::Uint8>(g), static_cast<sf::Uint8>(b)));

            temp.setOutlineColor(sf::Color::White);
            temp.setOutlineThickness(3.f);
        } else {
            temp.setFillColor(lose[i].getFillColor());
            temp.setPosition(lose[i].getPosition());
            temp.setOutlineThickness(0.f);
        }
        window.draw(temp);
    }
}

void GameController::MoveUp(bool isLoseMenu)
{
    if (selectedItemIndex - 1 >= 0)
    {
        if (isLoseMenu) {
            lose[selectedItemIndex].setFillColor(sf::Color::White);
            selectedItemIndex--;
        } else {
            menu[selectedItemIndex].setFillColor(sf::Color::White);
            selectedItemIndex--;
        }
    }
}

void GameController::MoveDown(bool isLoseMenu)
{
    if (selectedItemIndex + 1 < MAX_NUMBER_OF_ITEMS)
    {
        if (isLoseMenu) {
            lose[selectedItemIndex].setFillColor(sf::Color::White);
            selectedItemIndex++;
        } else {
            menu[selectedItemIndex].setFillColor(sf::Color::White);
            selectedItemIndex++;
        }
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