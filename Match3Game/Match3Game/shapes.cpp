#include "Shapes.h"

Shapes::~Shapes()
{
}

void Shapes::loadShapes(string shape1, string shape2, string shape3, string shape4, string shape5)
{
    if (!textures[0].loadFromFile(shape1)) {
        std::cerr << "Error: No se pudo cargar " << shape1 << std::endl;
    }
    if (!textures[1].loadFromFile(shape2)) {
        std::cerr << "Error: No se pudo cargar " << shape2 << std::endl;
    }
    if (!textures[2].loadFromFile(shape3)) {
        std::cerr << "Error: No se pudo cargar " << shape3 << std::endl;
    }
    if (!textures[3].loadFromFile(shape4)) {
        std::cerr << "Error: No se pudo cargar " << shape4 << std::endl;
    }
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
    if (shapeType >= 0 && shapeType < 5)
    {
        float offset = 0.f;
        // Si es la celda especial, aplica desplazamiento animado solo en X
        if (specialCell.x == x / 75 && specialCell.y == y / 75) {
            offset = 8.f * sin(time * 3.f);
        }
        shapeSprites[shapeType].setPosition(x + offset, y);
        sf::Color color = shapeSprites[shapeType].getColor();
        color.a = alpha;
        shapeSprites[shapeType].setColor(color);
        window.draw(shapeSprites[shapeType]);
        shapeSprites[shapeType].setColor(sf::Color::White);
    }
}