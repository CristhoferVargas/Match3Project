#pragma once
#include <SFML/Graphics.hpp>

class SpecialShapes
{
private:
	int shapeType;
	sf::Texture texture;
	sf::Sprite shapeSprite;
public:
	SpecialShapes(int type) : shapeType(type) {}
	virtual void setShape(int type) = 0;
	virtual void setShapeTexture(const std::string& filepath) = 0;
	virtual void drawShape(sf::RenderWindow& window, int x, int y, sf::Uint8 alpha = 255) = 0;
};

