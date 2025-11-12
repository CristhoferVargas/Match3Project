#include "RainbowShape.h"
#include <iostream>

void RainbowShape::setShape(int type)
{
    shapeType = type;
}

void RainbowShape::setShapeTexture(const std::string& filepath)
{
    if (!texture.loadFromFile(filepath)) {
        std::cerr << "Warning: RainbowShape failed to load texture: " << filepath << std::endl;
        textureLoaded = false;
        return;
    }
    textureLoaded = true;
    sprite.setTexture(texture);
    // Ajuste a celda de 75x75 (como usas en el main)
    const float target = 75.f;
    if (texture.getSize().x > 0 && texture.getSize().y > 0) {
        sprite.setOrigin(texture.getSize().x * 0.5f, texture.getSize().y * 0.5f);
        sprite.setScale(target / texture.getSize().x, target / texture.getSize().y);
    }
}

void RainbowShape::update(float dt)
{
    // rotación
    angle += 120.f * dt;          // 120°/s
    if (angle > 360.f) angle -= 360.f;

    // pulso (escala suave 0.9–1.1)
    pulseT += dt;
    if (pulseT > 1000.f) pulseT = 0.f; // evitar overflow
}

void RainbowShape::drawShape(sf::RenderWindow& window, int x, int y, sf::Uint8 alpha)
{
    if (!textureLoaded) {
        // fallback visible shape so player sees rainbow even if texture missing
        sf::CircleShape circ(28.f);
        circ.setOrigin(28.f, 28.f);
        circ.setPosition(static_cast<float>(x) + 37.5f, static_cast<float>(y) + 37.5f);
        sf::Color fill(200, 140, 255, alpha);
        circ.setFillColor(fill);
        window.draw(circ);
        return;
    }

    if (!sprite.getTexture()) return;

    // aplicar animación calculada en update()
    const float s = 1.0f + 0.1f * std::sin(pulseT * 6.28318f * 1.5f); // ~1.5 Hz
    sprite.setRotation(angle);
    // sprite already has base scale, multiply it temporarily
    sprite.setScale((texture.getSize().x > 0 ? (75.f / texture.getSize().x) : 1.f) * s,
                    (texture.getSize().y > 0 ? (75.f / texture.getSize().y) : 1.f) * s);

    // posición al centro de la celda 75x75
    sprite.setPosition(static_cast<float>(x) + 37.5f, static_cast<float>(y) + 37.5f);

    // alpha
    sf::Color c = sprite.getColor();
    c.a = alpha;
    sprite.setColor(c);

    window.draw(sprite);

    // restaurar escala base (evita acumular el pulso frame a frame)
    if (sprite.getTexture()) {
        const sf::Vector2u ts = sprite.getTexture()->getSize();
        if (ts.x > 0 && ts.y > 0) {
            sprite.setScale(75.f / ts.x, 75.f / ts.y);
        }
    }
}
