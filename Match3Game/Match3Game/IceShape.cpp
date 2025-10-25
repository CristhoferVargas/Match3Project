#include "IceShape.h"

void IceShape::setShape(int type)
{
	shapeType = type;
	// NOTE: Always use brackets in for or if statements block
	for (int y = 0; y < 8; ++y)
	// NOTE: Always use brackets in for or if statements block
		for (int x = 0; x < 8; ++x)
			health[y][x] = 0;	
}

void IceShape::setShapeTexture(const std::string& filepath)
{
	if (!texture.loadFromFile(filepath)) {
		// NOTE: complete this block, it is important deal with errors
	}
	shapeSprite.setTexture(texture);
	float targetSize = 75.f;
	if (texture.getSize().x > 0 && texture.getSize().y > 0) {
		shapeSprite.setScale(
			targetSize / texture.getSize().x,
			targetSize / texture.getSize().y
		);
	}
}

void IceShape::drawShape(sf::RenderWindow& window, int x, int y, sf::Uint8 alpha)
{
	shapeSprite.setPosition(x, y);
	sf::Color color = shapeSprite.getColor();
	color.a = alpha;
	shapeSprite.setColor(color);
	window.draw(shapeSprite);
	shapeSprite.setColor(sf::Color::White);
}

void IceShape::doSpecialEffect(int x, int y, int add) {
	// NOTE: Always use brackets in for or if statements block
	if (x < 0 || x >= 8 || y < 0 || y >= 8) return;
	health[y][x] += add;
}

int IceShape::getHealth(int x, int y) {
	return health[y][x];
}

void IceShape::resetHealth() {
	// NOTE: Always use brackets in for or if statements block
	for (int y = 0; y < 8; ++y)
		for (int x = 0; x < 8; ++x)
			health[y][x] = 0;
}