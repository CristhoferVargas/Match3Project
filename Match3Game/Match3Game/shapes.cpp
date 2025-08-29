#include "shapes.h"

shapes::~shapes()
{
}

void shapes::loadShapes(string shape1, string shape2, string shape3, string shape4, string shape5)
{
	if (!textures[0].loadFromFile(shape1))
	{
		// handle error
	}
	if (!textures[1].loadFromFile(shape2))
	{
		// handle error
	}
	if (!textures[2].loadFromFile(shape3))
	{
		// handle error
	}
	if (!textures[3].loadFromFile(shape4))
	{
		// handle error
	}
	if (!textures[4].loadFromFile(shape5))
	{
		// handle error
	}
	for (int i = 0; i < 5; i++)
	{
		shapeSprites[i].setTexture(textures[i]);
		shapeSprites[i].setScale(50.f / textures[i].getSize().x, 50.f / textures[i].getSize().y);
	}
}

void shapes::drawShape(sf::RenderWindow& window, int shapeType, int x, int y)
{
	if (shapeType < 0 || shapeType >= 5)
	{
		std::cerr << "Invalid shape type: " << shapeType << std::endl;
		return;
	}
	shapeSprites[shapeType].setPosition(static_cast<float>(x), static_cast<float>(y));
	window.draw(shapeSprites[shapeType]);
}