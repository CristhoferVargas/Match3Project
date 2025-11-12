#include "GameController.h"
#include <algorithm>
#include <cmath>

static sf::Color auraRedA(float a) { return sf::Color(255, 60, 60, static_cast<sf::Uint8>(a)); }

GameController::GameController(float width, float height) {
    font.loadFromFile("resources/fonts/panicko.ttf");

    // --- Menú principal ---
    menu[0].setFont(font);
    menu[0].setFillColor(sf::Color::White);
    menu[0].setString("Start Game");
    menu[0].setCharacterSize(50);
    menu[0].setPosition(sf::Vector2f(width / 2 - menu[0].getGlobalBounds().width / 2, height / (MAX_NUMBER_OF_ITEMS + 1) * 1));
    menuBasePositions[0] = menu[0].getPosition();

    menu[1].setFont(font);
    menu[1].setFillColor(sf::Color::White);
    menu[1].setString("How to Play");
    menu[1].setCharacterSize(50);
    menu[1].setPosition(sf::Vector2f(width / 2 - menu[1].getGlobalBounds().width / 2, height / (MAX_NUMBER_OF_ITEMS + 1) * 2));
    menuBasePositions[1] = menu[1].getPosition();

    menu[2].setFont(font);
    menu[2].setFillColor(sf::Color::White);
    menu[2].setString("Exit");
    menu[2].setCharacterSize(50);
    menu[2].setPosition(sf::Vector2f(width / 2 - menu[2].getGlobalBounds().width / 2, height / (MAX_NUMBER_OF_ITEMS + 1) * 3));
    menuBasePositions[2] = menu[2].getPosition();

    // --- Pantalla derrota ---
    lose[0].setFont(font);
    lose[0].setFillColor(sf::Color::White);
    lose[0].setString("Game Over");
    lose[0].setCharacterSize(50);

    lose[1].setFont(font);
    lose[1].setFillColor(sf::Color::White);
    lose[1].setCharacterSize(42);

    lose[2].setFont(font);
    lose[2].setFillColor(sf::Color::White);
    lose[2].setString("Return");
    lose[2].setCharacterSize(50);

    // Posiciones base derrota (centradas verticalmente)
    float midX = width * 0.5f;
    float y1 = height / (MAX_NUMBER_OF_ITEMS + 1) * 1;
    float y2 = height / (MAX_NUMBER_OF_ITEMS + 1) * 2;
    float y3 = height / (MAX_NUMBER_OF_ITEMS + 1) * 3;

    lose[0].setPosition(midX - lose[0].getGlobalBounds().width / 2, y1);
    lose[1].setPosition(midX - lose[1].getGlobalBounds().width / 2 - 155, y2); // se recoloca en drawLoseScreen
    lose[2].setPosition(midX - lose[2].getGlobalBounds().width / 2, y3);

    // --- Selector de niveles ---
    for (int i = 0; i < MAX_LEVELS; ++i) {
        levelSelector[i].setFont(font);
        levelSelector[i].setFillColor(sf::Color::White);
        levelSelector[i].setCharacterSize(50);
        std::string label;
        if (i == 0) label = "Level Selection";
        else if (i == MAX_LEVELS - 1) label = "Return";
        else label = "";
        levelSelector[i].setString(label);

        int rowIndex = std::min(i, MAX_NUMBER_OF_ITEMS - 1);
        levelSelector[i].setPosition(
            sf::Vector2f(width / 2 - levelSelector[i].getGlobalBounds().width / 2, height / (MAX_NUMBER_OF_ITEMS + 1) * (rowIndex + 1)));
    }

    // --- How To Play ---
    howTitle.setFont(font);
    howTitle.setCharacterSize(54);
    howTitle.setFillColor(sf::Color::White);
    howTitle.setString("How to Play");

    const char* lines[] = {
        "Make lines of 3+ to score.",
        "T shape (4) creates: Brush — x2 points with rainbow ring.",
        "Line of 5 creates: Rainbow — swap to clear all of a color.",
        "Rainbow + Rainbow: wipes the whole board.",
        "Ice (type 5): gets damaged next to matches — break it!",
        "Hard Mode (SPACE in Level Select): disables special spawns."
    };
    for (int i = 0; i < 6; ++i) {
        howLines[i].setFont(font);
        howLines[i].setCharacterSize(28);
        howLines[i].setFillColor(sf::Color(220, 220, 220));
        howLines[i].setString(lines[i]);
    }
}

GameController::~GameController() {}

void GameController::centerHorizontally(sf::Text& t, float y, sf::RenderWindow& window) {
    t.setPosition(window.getSize().x * 0.5f - t.getGlobalBounds().width * 0.5f, y);
}

void GameController::drawTitleScreen(sf::RenderWindow& window) {
    float time = clock.getElapsedTime().asSeconds();
    float amplitude = 8.0f;
    float speed = 3.0f;

    for (int i = 0; i < MAX_NUMBER_OF_ITEMS; ++i) {
        sf::Text temp = menu[i];
        if (i == selectedItemIndex) {
            sf::Vector2f basePos = menuBasePositions[i];
            temp.setPosition(basePos.x, basePos.y + std::sin(time * speed) * amplitude);
            float r = std::sin(time * 2.0f) * 127 + 128;
            float g = std::sin(time * 2.0f + 2.0f) * 127 + 128;
            float b = std::sin(time * 2.0f + 4.0f) * 127 + 128;
            temp.setFillColor(sf::Color((sf::Uint8)r, (sf::Uint8)g, (sf::Uint8)b));
            temp.setOutlineColor(sf::Color::White);
            temp.setOutlineThickness(3.f);
        }
        else {
            temp.setFillColor(menu[i].getFillColor());
            temp.setPosition(menuBasePositions[i]);
            temp.setOutlineThickness(0.f);
        }
        centerHorizontally(temp, temp.getPosition().y, window);
        window.draw(temp);
    }
}

void GameController::drawLevelSelector(sf::RenderWindow& window, bool hardModeVisual) {
    float time = clock.getElapsedTime().asSeconds();
    float amplitude = 8.0f;
    float speed = 3.0f;

    levelSelector[1].setString("Selected Level: " + std::to_string(selectedLevel));
    centerHorizontally(levelSelector[1], levelSelector[1].getPosition().y, window);

    for (int i = 0; i < MAX_LEVELS; ++i) {
        sf::Text temp = levelSelector[i];

        if (i == 0) {
            // título fijo
            centerHorizontally(temp, temp.getPosition().y, window);
            window.draw(temp);
            continue;
        }

        if (i == selectedItemIndex) {
            sf::Vector2f basePos = levelSelector[i].getPosition();
            temp.setPosition(basePos.x, basePos.y + std::sin(time * speed) * amplitude);
            float r = std::sin(time * 2.0f) * 127 + 128;
            float g = std::sin(time * 2.0f + 2.0f) * 127 + 128;
            float b = std::sin(time * 2.0f + 4.0f) * 127 + 128;
            temp.setFillColor(sf::Color((sf::Uint8)r, (sf::Uint8)g, (sf::Uint8)b));
            temp.setOutlineColor(hardModeVisual ? auraRedA(255) : sf::Color::White);
            temp.setOutlineThickness(3.f);
        }
        else {
            temp.setFillColor(levelSelector[i].getFillColor());
            temp.setPosition(levelSelector[i].getPosition());
            temp.setOutlineThickness(0.f);
        }

        centerHorizontally(temp, temp.getPosition().y, window);
        window.draw(temp);
    }
}

void GameController::drawLoseScreen(sf::RenderWindow& window, int puntuation, const std::array<int, 3>& top, int levelPlayed) {
    float time = clock.getElapsedTime().asSeconds();
    float amplitude = 8.0f;
    float speed = 3.0f;

    sf::Text title = lose[0];
    centerHorizontally(title, title.getPosition().y, window);
    window.draw(title);

    sf::Text score = lose[1];
    score.setString("Final score: " + std::to_string(puntuation));
    centerHorizontally(score, score.getPosition().y, window);
    window.draw(score);

    sf::Text records;
    records.setFont(font);
    records.setCharacterSize(32);
    records.setFillColor(sf::Color::White);
    records.setString("Records (Level " + std::to_string(levelPlayed) + "): "
        + std::to_string(top[0]) + "  " + std::to_string(top[1]) + "  " + std::to_string(top[2]));
    centerHorizontally(records, score.getPosition().y + 45.f, window);
    window.draw(records);

    sf::Text ret = lose[2];
    if (loseSelectedIndex == 2) {
        sf::Vector2f basePos = ret.getPosition();
        ret.setPosition(basePos.x, basePos.y + std::sin(time * speed) * amplitude);
        ret.setOutlineColor(sf::Color::White);
        ret.setOutlineThickness(3.f);
    }
    else {
        ret.setOutlineThickness(0.f);
    }
    centerHorizontally(ret, ret.getPosition().y, window);
    window.draw(ret);
}

void GameController::drawHowToPlay(sf::RenderWindow& window) {
    centerHorizontally(howTitle, 60.f, window);
    window.draw(howTitle);

    float y = 140.f;
    for (int i = 0; i < 6; ++i) {
        sf::Text line = howLines[i];
        centerHorizontally(line, y, window);
        window.draw(line);
        y += 42.f;
    }
}

void GameController::moveUp(bool isLoseMenu) {
    if (isLoseMenu) {
        if (loseSelectedIndex - 1 >= 0) loseSelectedIndex--;
        return;
    }
    if (selectedItemIndex - 1 >= 0) {
        selectedItemIndex--;
    }
}

void GameController::moveDown(bool isLoseMenu) {
    if (isLoseMenu) {
        if (loseSelectedIndex + 1 < MAX_NUMBER_OF_ITEMS) loseSelectedIndex++;
        return;
    }
    if (selectedItemIndex + 1 < MAX_NUMBER_OF_ITEMS) {
        selectedItemIndex++;
    }
}

void GameController::moveRight() {
    if (selectedLevel < 4) selectedLevel++;
}

void GameController::moveLeft() {
    if (selectedLevel > 1) selectedLevel--;
}

void GameController::setBackground() {
    backgroundTexture.loadFromFile("resources/images/menuBackground.png");
    backgroundSprite.setTexture(backgroundTexture);
    backgroundSprite.setPosition(0, 0);
}

void GameController::displayBackground(sf::RenderWindow& window) {
    window.draw(backgroundSprite);
}