#include "RainbowShape.h"
#include "GameBoard.h"

RainbowShape::RainbowShape(int type)
    : SpecialShapes(type),
    shapeType(type)
{
}

void RainbowShape::setShape(int type)
{
    shapeType = type;
}

void RainbowShape::setShapeTexture(const std::string& filepath)
{
    if (!texture.loadFromFile(filepath)) {
        return;
    }
    shapeSprite.setTexture(texture);

    const float targetSize = 75.f;
    if (texture.getSize().x > 0 && texture.getSize().y > 0) {
        shapeSprite.setScale(
            targetSize / texture.getSize().x,
            targetSize / texture.getSize().y
        );
    }
}

void RainbowShape::drawShape(sf::RenderWindow& window, int x, int y, sf::Uint8 alpha)
{
    shapeSprite.setPosition(static_cast<float>(x), static_cast<float>(y));
    sf::Color c = shapeSprite.getColor();
    c.a = alpha;
    shapeSprite.setColor(c);
    window.draw(shapeSprite);
    shapeSprite.setColor(sf::Color::White);
}

void RainbowShape::doColorBomb(GameBoard& board, int targetType)
{
    if (targetType < 0) return;

    for (int r = 0; r < 8; ++r) {
        for (int c = 0; c < 8; ++c) {
            if (board.getCell(r, c) == targetType) {
                board.setMatch(r, c, true);
            }
        }
    }
}

void RainbowShape::doBoardBomb(GameBoard& board)
{
    for (int r = 0; r < 8; ++r) {
        for (int c = 0; c < 8; ++c) {
            int v = board.getCell(r, c);
            if (v != -1) {
                board.setMatch(r, c, true);
            }
        }
    }
}
