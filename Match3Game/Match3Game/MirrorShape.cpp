#include "MirrorShape.h"
#include <iostream>

MirrorShape::MirrorShape(int type)
    : SpecialShapes(type),
    shapeType(type),
    animating(false),
    animTime(0.f),
    animDuration(0.f)
{
}

void MirrorShape::setShape(int type)
{
    shapeType = type;
}

void MirrorShape::setShapeTexture(const std::string& filepath)
{
    if (!texture.loadFromFile(filepath)) {
        std::cerr << "Warning: MirrorShape failed to load texture: " << filepath << std::endl;
        sprite = sf::Sprite(); // keep sprite empty
    } else {
        sprite.setTexture(texture);
        float targetSize = 75.f;
        if (texture.getSize().x > 0 && texture.getSize().y > 0) {
            sprite.setScale(
                targetSize / texture.getSize().x,
                targetSize / texture.getSize().y
            );
        }
    }
}

void MirrorShape::drawShape(sf::RenderWindow& window, int x, int y, sf::Uint8 alpha)
{
    if (!sprite.getTexture()) {
        // fallback rectangle so mirror is visible even if texture missing
        sf::RectangleShape rect(sf::Vector2f(64.f, 64.f));
        rect.setOrigin(32.f, 32.f);
        rect.setPosition(static_cast<float>(x) + 37.5f, static_cast<float>(y) + 37.5f);
        rect.setFillColor(sf::Color(200, 220, 255, alpha));
        rect.setOutlineColor(sf::Color::White);
        rect.setOutlineThickness(2.f);
        window.draw(rect);
        return;
    }

    sprite.setPosition(static_cast<float>(x), static_cast<float>(y));
    sf::Color c = sprite.getColor();
    c.a = alpha;
    sprite.setColor(c);
    window.draw(sprite);
    sprite.setColor(sf::Color::White);
}

void MirrorShape::applyMirrorEffect(GameBoard& board)
{
    int temp[8][8];
    for (int r = 0; r < 8; ++r)
        for (int c = 0; c < 8; ++c)
            temp[r][c] = board.getCell(r, c);

    for (int r = 4; r < 8; ++r)
        for (int c = 0; c < 8; ++c)
            temp[r - 4][c] = temp[r][c];

    for (int r = 0; r < 8; ++r)
        for (int c = 4; c < 8; ++c)
            temp[r][c - 4] = temp[r][c];

    for (int r = 0; r < 8; ++r)
        for (int c = 0; c < 8; ++c)
            board.setCell(r, c, temp[r][c]);

    animCells.clear();
    for (int r = 0; r < 4; ++r)
        for (int c = 0; c < 8; ++c)
            animCells.push_back(sf::Vector2i(c, r));
    for (int r = 0; r < 8; ++r)
        for (int c = 0; c < 4; ++c)
            animCells.push_back(sf::Vector2i(c, r));

    startAnimation(animCells, 0.4f);
}

void MirrorShape::startAnimation(const std::vector<sf::Vector2i>& cells, float duration)
{
    animCells = cells;
    animDuration = duration;
    animTime = 0.f;
    animating = true;
}

void MirrorShape::update(float dt)
{
    if (!animating) return;
    animTime += dt;
    if (animTime >= animDuration) {
        animating = false;
        animTime = 0.f;
    }
}

void MirrorShape::drawOverlay(sf::RenderWindow& window, int cellSize)
{
    if (!animating) return;

    float t = animTime / animDuration;
    if (t < 0.f) t = 0.f;
    if (t > 1.f) t = 1.f;

    float scale = 1.0f + 0.25f * std::sin(t * 3.1415926f);
    sf::Color col(255, 255, 255, static_cast<sf::Uint8>(120 + 100 * (1.f - t)));

    sf::RectangleShape rect;
    rect.setSize(sf::Vector2f(static_cast<float>(cellSize), static_cast<float>(cellSize)));
    rect.setFillColor(col);
    rect.setOrigin(cellSize * 0.5f, cellSize * 0.5f);

    for (const auto& p : animCells) {
        float cx = p.x * cellSize + cellSize * 0.5f;
        float cy = p.y * cellSize + cellSize * 0.5f;
        rect.setPosition(cx, cy);
        rect.setScale(scale, scale);
        window.draw(rect);
    }
}
