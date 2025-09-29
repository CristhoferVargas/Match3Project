#pragma once
#include <SFML/Graphics.hpp>

#define MAX_NUMBER_OF_ITEMS 3
class GameController
{
private:
	int selectedItemIndex;
	sf::Font font;
	sf::Text menu[MAX_NUMBER_OF_ITEMS];
	sf::Texture backgroundTexture;
	sf::Sprite backgroundSprite;
	sf::Clock clock;
	sf::Text lose[MAX_NUMBER_OF_ITEMS];
	sf::Vector2f menuBasePositions[MAX_NUMBER_OF_ITEMS];
public:
	GameController(float width, float height);
	~GameController();
	void drawTittleScreen(sf::RenderWindow& window);
	void drawLoseScreen(sf::RenderWindow& window, int puntuation);
	void setBackground();
	void displayBackground(sf::RenderWindow& window);
	int getSelectedItemIndex() { return selectedItemIndex; }
	void MoveUp(bool isLoseMenu); // CHECK: debe seguir el estandar de nombres para funciones
	void MoveDown(bool isLoseMenu); // CHECK: debe seguir el estandar de nombres para funciones
};

