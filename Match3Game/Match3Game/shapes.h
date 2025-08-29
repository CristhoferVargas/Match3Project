#pragma once
#include <SFML/Graphics.hpp>
#include <iostream>

using namespace std;

class shapes
{
private:
	sf::Texture textures[5];
	sf::Sprite shapeSprites[5];
public:
	~shapes();
	void loadShapes(string shape1, string shape2, string shape3, string shape4, string shape5);
	void drawShape(sf::RenderWindow& window, int shapeType, int x, int y);
};

