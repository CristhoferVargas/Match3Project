#pragma once
#include <SFML/Graphics.hpp>
#include <string>
#include "SpecialShapes.h"
#include "GameBoard.h"

class BrushShape : public SpecialShapes
{
private:
    int shapeType;
    sf::Texture texture;
    sf::Sprite shapeSprite;
    int buffType;
    float remaining;
    float angle;

public:
    explicit BrushShape(int type);

	int getShapeType() const { return shapeType; }

    void setShape(int type) override;
    void setShapeTexture(const std::string& filepath) override;
    void drawShape(sf::RenderWindow& window, int x, int y, sf::Uint8 alpha = 255) override;

    void update(float dt);
    void trigger(int targetType, float seconds);
    bool isActive() const { return remaining > 0.f; }
    int  getBuffType() const { return buffType; }

    void drawOverlay(sf::RenderWindow& window, GameBoard& board, int cellSize);
    void doSpecialEffect(int x, int y, int add);
};
