#include "BrushShape.h"
#include <cmath>

static sf::Color hsv(float h, float s, float v) {
    float c = v * s;
    float x = c * (1.f - std::fabs(std::fmod(h / 60.f, 2.f) - 1.f));
    float m = v - c;
    float r = 0, g = 0, b = 0;
    if (0.f <= h && h < 60.f) { r = c; g = x; b = 0; }
    else if (60.f <= h && h < 120.f) { r = x; g = c; b = 0; }
    else if (120.f <= h && h < 180.f) { r = 0; g = c; b = x; }
    else if (180.f <= h && h < 240.f) { r = 0; g = x; b = c; }
    else if (240.f <= h && h < 300.f) { r = x; g = 0; b = c; }
    else { r = c; g = 0; b = x; }
    return sf::Color(
        static_cast<sf::Uint8>((r + m) * 255.f),
        static_cast<sf::Uint8>((g + m) * 255.f),
        static_cast<sf::Uint8>((b + m) * 255.f)
    );
}

BrushShape::BrushShape(int type)
    : SpecialShapes(type), shapeType(type), buffType(-1), remaining(0.f), angle(0.f)
{
}

void BrushShape::setShape(int type)
{
    shapeType = type;
    buffType = -1;
    remaining = 0.f;
    angle = 0.f;
}

void BrushShape::setShapeTexture(const std::string& filepath)
{
    if (!texture.loadFromFile(filepath)) {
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

void BrushShape::drawShape(sf::RenderWindow& window, int x, int y, sf::Uint8 alpha)
{
    shapeSprite.setPosition(static_cast<float>(x), static_cast<float>(y));
    sf::Color color = shapeSprite.getColor();
    color.a = alpha;
    shapeSprite.setColor(color);
    window.draw(shapeSprite);
    shapeSprite.setColor(sf::Color::White);
}

void BrushShape::trigger(int targetType, float seconds) {
    buffType = targetType;
    remaining = seconds;
    angle = 0.f;
}

void BrushShape::update(float dt) {
    if (remaining > 0.f) {
        remaining -= dt;
        if (remaining <= 0.f) { remaining = 0.f; buffType = -1; }
        angle += 200.f * dt;
        if (angle >= 360.f) angle -= 360.f;
    }
}

void BrushShape::drawOverlay(sf::RenderWindow& window, GameBoard& board, int cellSize)
{
    if (!isActive() || buffType < 0) return;

    for (int r = 0; r < 8; ++r) {
        for (int c = 0; c < 8; ++c) {
            if (board.getCell(r, c) != buffType) continue;

            float hue = std::fmod(angle + (r * 8 + c) * 20.f, 360.f);
            sf::CircleShape ring(cellSize * 0.48f);
            ring.setFillColor(sf::Color(0, 0, 0, 0));
            ring.setOutlineThickness(4.f);
            ring.setOutlineColor(hsv(hue, 1.f, 1.f));
            ring.setOrigin(ring.getRadius(), ring.getRadius());
            ring.setPosition(c * cellSize + cellSize * 0.5f, r * cellSize + cellSize * 0.5f);
            window.draw(ring);
        }
    }
}

void BrushShape::doSpecialEffect(int, int, int) {
}
