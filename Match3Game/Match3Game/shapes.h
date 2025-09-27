#pragma once
#include <SFML/Graphics.hpp>
#include <iostream>

using namespace std;

class Shapes
{
private:
	sf::Texture textures[5];		// CHECK: Evite usar numeros mágicos
	sf::Sprite shapeSprites[5];
public:
	~Shapes();
	void loadShapes(string shape1, string shape2, string shape3, string shape4, string shape5);
	// CHECK: Comentario innecesario o código muerto
	// alpha: valor entre 0 (transparente) y 255 (opaco)
	void drawShape(sf::RenderWindow& window, int shapeType, int x, int y, sf::Uint8 alpha = 255, sf::Vector2i specialCell = sf::Vector2i(-1, -1), float time = 0.f);
};

