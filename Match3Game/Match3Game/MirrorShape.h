#pragma once
#include <SFML/Graphics.hpp>
#include <vector>
#include "SpecialShapes.h"
#include "GameBoard.h"

class MirrorShape : public SpecialShapes
{
private:
    int shapeType;
    sf::Texture texture;
    sf::Sprite sprite;

    bool animating;
    float animTime;
    float animDuration;
    std::vector<sf::Vector2i> animCells;

public:
    MirrorShape(int type);

    void setShape(int type) override;
    void setShapeTexture(const std::string& filepath) override;
    void drawShape(sf::RenderWindow& window, int x, int y, sf::Uint8 alpha = 255) override;

    void applyMirrorEffect(GameBoard& board);

    void startAnimation(const std::vector<sf::Vector2i>& cells, float duration);
    void update(float dt);
    void drawOverlay(sf::RenderWindow& window, int cellSize);

    bool isAnimating() const { return animating; }
    int getShapeType() const { return shapeType; }
};
