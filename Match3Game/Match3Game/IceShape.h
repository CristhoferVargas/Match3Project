#pragma once
#include "SpecialShapes.h"
#include <SFML/Graphics.hpp>

class IceShape :
    public SpecialShapes
{
    private:
    int shapeType;
    sf::Texture texture;
	sf::Sprite shapeSprite;
    int health[8][8];
public:
    IceShape(int type) : SpecialShapes(type), shapeType(type) {};
    void setShape(int type) override;
	void setShapeTexture(const std::string& filepath) override;
	void drawShape(sf::RenderWindow& window, int x, int y, sf::Uint8 alpha = 255) override;
    void doSpecialEffect(int x, int y, int add);
    int getHealth(int x, int y);
	int getShapeType() { return shapeType; }
    void resetHealth();
};

