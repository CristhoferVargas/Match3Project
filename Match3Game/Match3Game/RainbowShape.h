#pragma once
#include <SFML/Graphics.hpp>
#include "SpecialShapes.h"
#include <cmath>

class RainbowShape : public SpecialShapes
{
private:
    int shapeType;
    sf::Texture texture;
    sf::Sprite  sprite;

    // Animación
    float angle;      // rotación continua
    float pulseT;     // tiempo acumulado para "latido"

    // fallback when texture fails to load
    bool textureLoaded = false;

public:
    RainbowShape(int type) : SpecialShapes(type), shapeType(type), angle(0.f), pulseT(0.f), textureLoaded(false) {}

    void setShape(int type) override;
    void setShapeTexture(const std::string& filepath) override;
    void drawShape(sf::RenderWindow& window, int x, int y, sf::Uint8 alpha = 255) override;

    // NUEVO: animación por frame
    void update(float dt);

    // Utilidad para tu main
    int  getShapeType() const { return shapeType; }
};
