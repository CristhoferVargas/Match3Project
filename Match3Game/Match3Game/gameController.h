#pragma once
#include <SFML/Graphics.hpp>
#include <array>
#include <string>

constexpr int MAX_NUMBER_OF_ITEMS = 3;     // Start, How to Play, Exit
constexpr int MAX_LEVELS = 6;      // [0] Título, [1] Selected Level, [2..4] Opciones, [5] Return

class GameController {
public:
    GameController(float width, float height);
    ~GameController();

    // Pantallas
    void drawTitleScreen(sf::RenderWindow& window);
    void drawLevelSelector(sf::RenderWindow& window, bool hardModeVisual);
    void drawLoseScreen(sf::RenderWindow& window, int puntuation, const std::array<int, 3>& top, int levelPlayed);
    void drawHowToPlay(sf::RenderWindow& window);

    // Navegación
    void moveUp(bool isLoseMenu);
    void moveDown(bool isLoseMenu);
    void moveRight();
    void moveLeft();

    // Selectores / getters
    int  getSelectedItemIndex() const { return selectedItemIndex; }
    void setSelectedItemIndex(int v) { selectedItemIndex = v; }
    int  getSelectedLevel() const { return selectedLevel; }
    void setSelectedLevel(int v) { selectedLevel = v; }
    int  getLastLevelSelectorIndex() const { return MAX_LEVELS - 1; }

    // Fondo
    void setBackground();
    void displayBackground(sf::RenderWindow& window);

private:
    sf::Font font;

    // Menú principal
    std::array<sf::Text, MAX_NUMBER_OF_ITEMS> menu{};
    std::array<sf::Vector2f, MAX_NUMBER_OF_ITEMS> menuBasePositions{};
    int selectedItemIndex = 0;

    // Pantalla derrota
    std::array<sf::Text, MAX_NUMBER_OF_ITEMS> lose{};
    int loseSelectedIndex = 0;

    // Selector de nivel
    std::array<sf::Text, MAX_LEVELS> levelSelector{};
    int selectedLevel = 1; // 1..4 jugables

    // How To
    sf::Text howTitle;
    std::array<sf::Text, 6> howLines{};

    // Fondo
    sf::Texture backgroundTexture;
    sf::Sprite  backgroundSprite;

    // Utilidades
    sf::Clock clock;
    void centerHorizontally(sf::Text& t, float y, sf::RenderWindow& window);
};
