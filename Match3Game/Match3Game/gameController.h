#pragma once
#include <SFML/Graphics.hpp>

#define MAX_NUMBER_OF_ITEMS 3
class gameController
{
private:
	int selectedItemIndex;
	sf::Font font;
	sf::Text menu[MAX_NUMBER_OF_ITEMS];
	sf::Texture backgroundTexture;
	sf::Sprite backgroundSprite;
public:
	gameController(float width, float height);
	~gameController();
	void draw(sf::RenderWindow& window);
	void setBackground();
	void displayBackground(sf::RenderWindow& window);
	int getSelectedItemIndex() { return selectedItemIndex; }
	void MoveUp();
	void MoveDown();
};

