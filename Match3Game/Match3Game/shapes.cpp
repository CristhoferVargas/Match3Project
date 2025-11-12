#include "Shapes.h"

Shapes::~Shapes()
{
}

void Shapes::loadShapes(string shape1, string shape2, string shape3, string shape4, string shape5)
{
    // NOTE: Complete this code it is important deal with errors
    if (!textures[0].loadFromFile(shape1)) {
        std::cerr << "Error: No se pudo cargar " << shape1 << std::endl;
    }// NOTE: Complete this code it is important deal with errors
    if (!textures[1].loadFromFile(shape2)) {
        std::cerr << "Error: No se pudo cargar " << shape2 << std::endl;
    }// NOTE: Complete this code it is important deal with errors
    if (!textures[2].loadFromFile(shape3)) {
        std::cerr << "Error: No se pudo cargar " << shape3 << std::endl;
    }// NOTE: Complete this code it is important deal with errors
    if (!textures[3].loadFromFile(shape4)) {
        std::cerr << "Error: No se pudo cargar " << shape4 << std::endl;
    }// NOTE: Complete this code it is important deal with errors
    if (!textures[4].loadFromFile(shape5)) {
        std::cerr << "Error: No se pudo cargar " << shape5 << std::endl;
    }
    float targetSize = 75.f;
    for (int i = 0; i < 5; i++)
    {
        shapeSprites[i].setTexture(textures[i]);
        if (textures[i].getSize().x > 0 && textures[i].getSize().y > 0) {
            shapeSprites[i].setScale(
                targetSize / textures[i].getSize().x,
                targetSize / textures[i].getSize().y
            );
        }
    }
}

void Shapes::drawShape(sf::RenderWindow& window, int shapeType, int x, int y, sf::Uint8 alpha, sf::Vector2i specialCell, float time)
{
    // NOTE: Always use brackets in for or if statements block
    if (shapeType == -1) return;
    if (shapeType >= 0 && shapeType < 5)
    {
        float offset = 0.f;
        if (specialCell.x == x / 75 && specialCell.y == y / 75) {
            offset = 8.f * sin(time * 3.f);
        }
        shapeSprites[shapeType].setPosition(x + offset, y);
        sf::Color color = shapeSprites[shapeType].getColor();
        color.a = alpha;
        shapeSprites[shapeType].setColor(color);
        window.draw(shapeSprites[shapeType]);
        shapeSprites[shapeType].setColor(sf::Color::White);
        color.a = 255;
        shapeSprites[shapeType].setColor(color);
    }
}