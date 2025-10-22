#pragma once
#include <SFML/Graphics.hpp>

#define MAX_NUMBER_OF_ITEMS 3
#define MAX_LEVELS 5
class GameController
{
private:
	int selectedItemIndex;
	int selectedLevel = 1;
	sf::Font font;
	sf::Text menu[MAX_NUMBER_OF_ITEMS], lose[MAX_NUMBER_OF_ITEMS], levelSelector[MAX_LEVELS];
	sf::Texture backgroundTexture;
	sf::Sprite backgroundSprite;
	sf::Clock clock;
	sf::Vector2f menuBasePositions[MAX_NUMBER_OF_ITEMS];
public:
	GameController(float width, float height);
	~GameController();
	void drawTittleScreen(sf::RenderWindow& window);
	void drawLevelSelector(sf::RenderWindow& window);
	void drawLoseScreen(sf::RenderWindow& window, int puntuation);
	void setBackground();
	void displayBackground(sf::RenderWindow& window);
	int getSelectedItemIndex() { return selectedItemIndex; }
	void moveUp(bool isLoseMenu);
	void moveDown(bool isLoseMenu);
	void moveRight();
	void moveLeft();
	int getSelectedLevel() { return selectedLevel; };
};

