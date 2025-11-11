#pragma once
#include <SFML/Graphics.hpp>
#include "SpecialShapes.h"

class GameBoard;

class RainbowShape : public SpecialShapes
{
private:
    int shapeType;
    sf::Texture texture;
    sf::Sprite shapeSprite;

public:
    RainbowShape(int type);

    void setShape(int type) override;
    void setShapeTexture(const std::string& filepath) override;
    void drawShape(sf::RenderWindow& window, int x, int y, sf::Uint8 alpha = 255) override;

    int getShapeType() const { return shapeType; }

    void doColorBomb(GameBoard& board, int targetType);
    void doBoardBomb(GameBoard& board);
};
