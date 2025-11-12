#include <SFML/Graphics.hpp>
#include <cstdlib>
#include <ctime>
#include <cmath>
#include <string>
#include <array>

#include "GameController.h"
#include "GameBoard.h"
#include "Shapes.h"
#include "Music.h"
#include "IceShape.h"
#include "BrushShape.h"
#include "SpecialShapes.h"
#include "RainbowShape.h"
#include "MirrorShape.h"
#include "SavesControlers.h"

// ----------------- Estado global -----------------
enum Screen { MENU = 0, LEVEL_SELECTOR = 1, GAME = 2, LOSE = 3, HOWTO = 4 };

static sf::RenderWindow window(sf::VideoMode(800, 600), "Match-3");
static GameController menu(window.getSize().x, window.getSize().y);

static Shapes shapeManager;
static Music  musicController;
static SavesControlers saves;

GameBoard* board = nullptr;
IceShape iceShape(5);
BrushShape brush(7);
RainbowShape rainbowShape(8 );
MirrorShape mirrorShape(6);

// Tipos de celda
static const int TYPE_ICE = 5;
static const int TYPE_BRUSH = 7;
static const int TYPE_RAINBOW = 8;
static const int TYPE_MIRROR = 6;

static int   screenState = MENU;
static bool  hardMode = false;
static int   levelPlayed = 1;

static sf::Vector2i click1(-1, -1), click2(-1, -1);
static bool firstClick = true;
static sf::Vector2i specialCell(-1, -1);
static sf::Clock timeClock;
static sf::Clock frameClock;

static bool inGameMusicStarted = false;
static int  currentMenuMusic = -1;
static int  currentInGameMusic = -1;

static bool timeUpHandled = false;
static int  moves = 20;

// Overlay selector (mensajes encima)
static std::string overlayMsg;
static float overlayMsgTime = 0.f; // se desvanece en 1s

// ----------------- Umbrales Hard por nivel -----------------
static int hardThresholdForLevel(int lvl) {
    switch (lvl) {
    case 1: return 1250;
    case 2: return 1500;
    case 3: return 3000;
    case 4: return 5000;
    default: return 999999;
    }
}
static bool isHardUnlocked(int lvl) {
    auto top3 = saves.getTop3(lvl);
    int best = std::max(top3[0], std::max(top3[1], top3[2]));
    return best >= hardThresholdForLevel(lvl);
}
static void forceHardOffIfLocked(int lvl) {
    if (!isHardUnlocked(lvl) && hardMode) {
        hardMode = false;
        overlayMsg = "Hard bloqueado: necesitas " + std::to_string(hardThresholdForLevel(lvl)) + " pts en L" + std::to_string(lvl);
        overlayMsgTime = 1.0f;
    }
}

// ----------------- Mensajes overlay -----------------
static void showOverlay(const std::string& s) { overlayMsg = s; overlayMsgTime = 1.0f; }

// ----------------- Hielo / Brocha helpers -----------------
static void applyIceSpecial(GameBoard& b, IceShape& ice, int addPerHit) {
    for (int r = 0; r < 8; ++r) {
        for (int c = 0; c < 8; ++c) {
            if (b.getCell(r, c) != ice.getShapeType()) continue;
            bool adj = (r > 0 && b.getMatches(r - 1, c)) ||
                (r < 7 && b.getMatches(r + 1, c)) ||
                (c > 0 && b.getMatches(r, c - 1)) ||
                (c < 7 && b.getMatches(r, c + 1));
            if (adj) ice.doSpecialEffect(c, r, addPerHit);
        }
    }
    for (int r = 0; r < 8; ++r)
        for (int c = 0; c < 8; ++c)
            if (ice.getHealth(c, r) > 2) b.setMatch(r, c, true);
}

static void drawIceOverlay(sf::RenderWindow& win, GameBoard& b, IceShape& ice, int cellSize = 75) {
    for (int r = 0; r < 8; ++r) {
        for (int c = 0; c < 8; ++c) {
            if (b.getCell(r, c) != ice.getShapeType()) continue;
            int h = ice.getHealth(c, r);
            int a = 255 - 80 * h;
            if (a < 0) a = 0;
            ice.drawShape(win, c * cellSize, r * cellSize, static_cast<sf::Uint8>(a));
        }
    }
}

static bool spawnBrushIfT4(GameBoard& b, BrushShape& br) {
    if (hardMode) return false;
    for (int r = 0; r < 8; ++r) {
        for (int c = 0; c < 8; ++c) {
            int v = b.getCell(r, c);
            if (v < 0 || v == br.getShapeType()) continue;

            bool u = (r > 1 && b.getCell(r - 1, c) == v && b.getCell(r - 2, c) == v);
            bool d = (r < 6 && b.getCell(r + 1, c) == v && b.getCell(r + 2, c) == v);
            bool l = (c > 1 && b.getCell(r, c - 1) == v && b.getCell(r, c - 2) == v);
            bool rr = (c < 6 && b.getCell(r, c + 1) == v && b.getCell(r, c + 2) == v);

            if (u && c > 0 && b.getCell(r - 1, c - 1) == v) { int cr = r - 1, cc = c;   b.setCell(cr, cc, br.getShapeType()); b.setMatch(cr, cc, false); return true; }
            if (u && c < 7 && b.getCell(r - 1, c + 1) == v) { int cr = r - 1, cc = c;   b.setCell(cr, cc, br.getShapeType()); b.setMatch(cr, cc, false); return true; }
            if (d && c > 0 && b.getCell(r + 1, c - 1) == v) { int cr = r + 1, cc = c;   b.setCell(cr, cc, br.getShapeType()); b.setMatch(cr, cc, false); return true; }
            if (d && c < 7 && b.getCell(r + 1, c + 1) == v) { int cr = r + 1, cc = c;   b.setCell(cr, cc, br.getShapeType()); b.setMatch(cr, cc, false); return true; }
            if (l && r > 0 && b.getCell(r - 1, c - 1) == v) { int cr = r, cc = c - 1; b.setCell(cr, cc, br.getShapeType()); b.setMatch(cr, cc, false); return true; }
            if (l && r < 7 && b.getCell(r + 1, c - 1) == v) { int cr = r, cc = c - 1; b.setCell(cr, cc, br.getShapeType()); b.setMatch(cr, cc, false); return true; }
            if (rr && r > 0 && b.getCell(r - 1, c + 1) == v) { int cr = r, cc = c + 1; b.setCell(cr, cc, br.getShapeType()); b.setMatch(cr, cc, false); return true; }
            if (rr && r < 7 && b.getCell(r + 1, c + 1) == v) { int cr = r + 1, cc = c + 1; b.setCell(cr, cc, br.getShapeType()); b.setMatch(cr, cc, false); return true; }
        }
    }
    return false;
}

static bool spawnMirrorIfSquare(GameBoard& b, MirrorShape& m) {
    if (hardMode) return false;
    for (int r = 0; r < 7; ++r) {
        for (int c = 0; c < 7; ++c) {
            int v = b.getCell(r, c);
            if (v < 0 || v == m.getShapeType()) continue;
            if (b.getCell(r, c + 1) == v && b.getCell(r + 1, c) == v && b.getCell(r + 1, c + 1) == v) {
                // coloca el mirror en la esquina superior izquierda del 2x2
                b.setCell(r, c, m.getShapeType());
                b.setMatch(r, c, false);
                return true;
            }
        }
    }
    return false;
}

static void applyRainbowBonusBeforeClear(GameBoard& b, BrushShape& rb) {
    if (!rb.isActive()) return;
    int t = rb.getBuffType();
    if (t < 0) return;
    int count = 0;
    for (int i = 0; i < 8; ++i)
        for (int j = 0; j < 8; ++j)
            if (b.getMatches(i, j) && b.getCell(i, j) == t) count++;
    if (count > 0) b.setPuntuation(b.getPuntuation() + 10 * count);
}

// ----------------- Arcoíris: generar por línea de 5 -----------------
static bool detectFiveLineAndSpawnRainbow(GameBoard& b) {
    bool spawned = false;

    // Horizontal
    for (int r = 0; r < 8; ++r) {
        int c = 0;
        while (c < 8) {
            int v = b.getCell(r, c);
            if (v < 0 || v == TYPE_RAINBOW || v == TYPE_ICE || v == TYPE_BRUSH) { ++c; continue; }
            int c2 = c + 1;
            while (c2 < 8 && b.getCell(r, c2) == v) ++c2;
            int len = c2 - c;
            if (len >= 5) {
                int center = c + len / 2;
                b.setCell(r, center, TYPE_RAINBOW);
                for (int x = c; x < c2; ++x) if (x != center) b.setMatch(r, x, true);
                spawned = true;
            }
            c = c2;
        }
    }

    // Vertical
    for (int c = 0; c < 8; ++c) {
        int r = 0;
        while (r < 8) {
            int v = b.getCell(r, c);
            if (v < 0 || v == TYPE_RAINBOW || v == TYPE_ICE || v == TYPE_BRUSH) { ++r; continue; }
            int r2 = r + 1;
            while (r2 < 8 && b.getCell(r2, c) == v) ++r2;
            int len = r2 - r;
            if (len >= 5) {
                int center = r + len / 2;
                b.setCell(center, c, TYPE_RAINBOW);
                for (int y = r; y < r2; ++y) if (y != center) b.setMatch(y, c, true);
                spawned = true;
            }
            r = r2;
        }
    }

    return spawned;
}

// ----------------- Swaps especiales -----------------
static bool areAdjacent(sf::Vector2i a, sf::Vector2i b) { int dx = std::abs(a.x - b.x), dy = std::abs(a.y - b.y); return (dx + dy == 1); }

// permitir swap si formaría cuadrado 2x2 (sin tocar GameBoard)
static bool formsSquareAnywhere(GameBoard& b) {
    for (int r = 0; r < 7; ++r)
        for (int c = 0; c < 7; ++c) {
            int v = b.getCell(r, c);
            if (v < 0) continue;
            if (b.getCell(r, c + 1) == v && b.getCell(r + 1, c) == v && b.getCell(r + 1, c + 1) == v) return true;
        }
    return false;
}
static bool formsSquareAfterSwap(GameBoard& b, int r1, int c1, int r2, int c2) {
    b.swapCells(r1, c1, r2, c2);
    bool ok = formsSquareAnywhere(b);
    b.swapCells(r1, c1, r2, c2);
    return ok;
}

static void useRainbowVsColor(GameBoard& b, int rr, int rc, int color) {
    for (int r = 0; r < 8; r++)
        for (int c = 0; c < 8; c++)
            if (b.getCell(r, c) == color) b.setMatch(r, c, true);
    b.setMatch(rr, rc, true); // borra la arcoíris también
}

static void useRainbowVsRainbow(GameBoard& b) {
    for (int r = 0; r < 8; r++)
        for (int c = 0; c < 8; c++)
            if (b.getCell(r, c) != -1) b.setMatch(r, c, true);
}

// ----------------- Eventos: Menú principal -----------------
static void handleMenuEvent(const sf::Event& e) {
    if (e.type != sf::Event::KeyPressed) return;
    if (e.key.code == sf::Keyboard::Up || e.key.code == sf::Keyboard::W) { menu.moveUp(false);  musicController.playSFX(1); }
    else if (e.key.code == sf::Keyboard::Down || e.key.code == sf::Keyboard::S) { menu.moveDown(false); musicController.playSFX(1); }
    else if (e.key.code == sf::Keyboard::Return) {
        int sel = menu.getSelectedItemIndex();
        if (sel == 0) { screenState = LEVEL_SELECTOR; musicController.playSFX(0); }
        else if (sel == 1) { screenState = HOWTO; musicController.playSFX(0); }
        else { window.close(); }
    }
    else if (e.key.code == sf::Keyboard::Escape) window.close();
}

// ----------------- Selector de niveles -----------------
static void beginLevelRun() {
    int level = menu.getSelectedLevel();
    levelPlayed = level;

    if (board) { delete board; board = nullptr; }
    board = new GameBoard(level);
    board->reRoll();
    board->setPuntuation(0);
    timeUpHandled = false;
    moves = 20;

    if (level == 2) board->startTimer(90);
    if (level == 3) board->startTimer(120);

    if (currentMenuMusic != -1) {
        musicController.stopMenuSound(currentMenuMusic);
        currentMenuMusic = -1;
    }
    inGameMusicStarted = false;

    screenState = GAME;
}

static void handleLevelSelectorEvent(const sf::Event& e) {
    if (e.type != sf::Event::KeyPressed) return;
    auto code = e.key.code;

    if (code == sf::Keyboard::Up || code == sf::Keyboard::W) { menu.moveUp(false);  musicController.playSFX(1); return; }
    if (code == sf::Keyboard::Down || code == sf::Keyboard::S) { menu.moveDown(false); musicController.playSFX(1); return; }
    if (code == sf::Keyboard::Right || code == sf::Keyboard::D) {
        menu.moveRight(); musicController.playSFX(1);
        forceHardOffIfLocked(menu.getSelectedLevel());
        return;
    }
    if (code == sf::Keyboard::Left || code == sf::Keyboard::A) {
        menu.moveLeft();  musicController.playSFX(1);
        forceHardOffIfLocked(menu.getSelectedLevel());
        return;
    }

    if (code == sf::Keyboard::Space) {
        int lvl = menu.getSelectedLevel();
        if (isHardUnlocked(lvl)) {
            hardMode = !hardMode;
            showOverlay(hardMode ? "Hard Mode ON" : "Hard Mode OFF");
        }
        else {
            hardMode = false;
            showOverlay("Hard bloqueado: necesitas " + std::to_string(hardThresholdForLevel(lvl)) + " pts en L" + std::to_string(lvl));
        }
        return;
    }

    if (code == sf::Keyboard::Return) {
        int idx = menu.getSelectedItemIndex();
        if (idx == 2) { // Return
            screenState = MENU;
            musicController.playSFX(0);
        }
        else if (idx == 1) { // Selected Level
            beginLevelRun();
        }
        else {
            showOverlay("Usa ←/→ para elegir nivel");
        }
        return;
    }

    if (code == sf::Keyboard::Escape) {
        screenState = MENU;
        musicController.playSFX(0);
    }
}

// ----------------- Juego: clicks -----------------
static void processMouseClickGameLoop() {
    if (firstClick) {
        click1 = sf::Mouse::getPosition(window);
        firstClick = false;
        musicController.playSFX(2);
        specialCell = sf::Vector2i(click1.x / 75, click1.y / 75);
        return;
    }

    click2 = sf::Mouse::getPosition(window);
    firstClick = true;
    sf::Vector2i cell1(click1.x / 75, click1.y / 75);
    sf::Vector2i cell2(click2.x / 75, click2.y / 75);

    if (!areAdjacent(cell1, cell2)) {
        musicController.playSFX(4);
        specialCell = sf::Vector2i(-1, -1);
        click1 = click2 = sf::Vector2i(-1, -1);
        return;
    }

    int t1 = board->getCell(cell1.y, cell1.x);
    int t2 = board->getCell(cell2.y, cell2.x);

    if (t1 == TYPE_ICE || t2 == TYPE_ICE) {
        musicController.playSFX(4);
        specialCell = sf::Vector2i(-1, -1);
        click1 = click2 = sf::Vector2i(-1, -1);
        return;
    }

    // Brocha usada
    if (t1 == TYPE_BRUSH || t2 == TYPE_BRUSH) {
        int brR = (t1 == TYPE_BRUSH) ? cell1.y : cell2.y;
        int brC = (t1 == TYPE_BRUSH) ? cell1.x : cell2.x;
        int target = (t1 == TYPE_BRUSH) ? t2 : t1;
        if (target >= 0) {
            brush.trigger(target, 5.0f);
            board->setCell(brR, brC, -1);
            board->dropCells();
            musicController.playSFX(3);
        }
        specialCell = sf::Vector2i(-1, -1);
        click1 = click2 = sf::Vector2i(-1, -1);
        return;
    }

    // Arcoíris usada
    if (t1 == TYPE_RAINBOW || t2 == TYPE_RAINBOW) {
        if (t1 == TYPE_RAINBOW && t2 == TYPE_RAINBOW) {
            useRainbowVsRainbow(*board);
        }
        else {
            int rr = (t1 == TYPE_RAINBOW) ? cell1.y : cell2.y;
            int rc = (t1 == TYPE_RAINBOW) ? cell1.x : cell2.x;
            int color = (t1 == TYPE_RAINBOW) ? t2 : t1;
            if (color >= 0) useRainbowVsColor(*board, rr, rc, color);
        }
        musicController.playSFX(3);
        board->clearMatches();
        board->dropCells();
        board->dampenCombos();
        specialCell = sf::Vector2i(-1, -1);
        click1 = click2 = sf::Vector2i(-1, -1);
        if (!board->isTimerActive()) moves--;
        return;
    }

    // Mirror usada
    if (t1 == TYPE_MIRROR || t2 == TYPE_MIRROR) {
        // ejecutar el efecto espejo y refrescar tablero
        mirrorShape.applyMirrorEffect(*board);
        musicController.playSFX(3);
        board->clearMatches();
        board->dropCells();
        board->dampenCombos();
        specialCell = sf::Vector2i(-1, -1);
        click1 = click2 = sf::Vector2i(-1, -1);
        if (!board->isTimerActive()) moves--;
        return;
    }

    // Swap normal o cuadrado permitido
    board->swapCells(cell1.y, cell1.x, cell2.y, cell2.x);
    bool valid = board->checkMatches() || formsSquareAfterSwap(*board, cell1.y, cell1.x, cell2.y, cell2.x);
    if (valid) {
        if (!board->isTimerActive()) moves--;
        musicController.playSFX(3);

        if (!hardMode) {
            spawnBrushIfT4(*board, brush);
            spawnMirrorIfSquare(*board, mirrorShape); // <- ensure mirrors spawn here too
            }
        detectFiveLineAndSpawnRainbow(*board); // genera arcoíris si hay línea de 5

        applyIceSpecial(*board, iceShape, 1);
        applyRainbowBonusBeforeClear(*board, brush);

        board->clearMatches();
        board->dropCells();
        board->dampenCombos();
    }
    else {
        board->swapCells(cell1.y, cell1.x, cell2.y, cell2.x);
        musicController.playSFX(4);
    }

    specialCell = sf::Vector2i(-1, -1);
    click1 = click2 = sf::Vector2i(-1, -1);
}

// ----------------- Derrota/Records -----------------
static void goToLoseAndSave() {
    int score = board ? board->getPuntuation() : 0;
    saves.updateHighscores(levelPlayed, score);
    saves.save();

    screenState = LOSE;
    if (currentInGameMusic != -1) {
        musicController.stopInGameSound(currentInGameMusic);
        currentInGameMusic = -1;
        inGameMusicStarted = false;
    }
}

static void handleLoseEvent(const sf::Event& e) {
    if (e.type != sf::Event::KeyPressed) return;
    if (e.key.code == sf::Keyboard::Up || e.key.code == sf::Keyboard::W) { menu.moveUp(true);  musicController.playSFX(1); return; }
    if (e.key.code == sf::Keyboard::Down || e.key.code == sf::Keyboard::S) { menu.moveDown(true); musicController.playSFX(1); return; }
    if (e.key.code == sf::Keyboard::Return || e.key.code == sf::Keyboard::Escape) {
        screenState = MENU;
        musicController.playSFX(0);
    }
}

// ----------------- How To Play -----------------
static void handleHowToEvent(const sf::Event& e) {
    if (e.type != sf::Event::KeyPressed) return;
    if (e.key.code == sf::Keyboard::Return || e.key.code == sf::Keyboard::Escape) {
        screenState = MENU;
        musicController.playSFX(0);
    }
}

static void drawHowTo() {
    menu.displayBackground(window);
    sf::Font f; f.loadFromFile("resources/fonts/panicko.ttf");

    sf::Text title("How to play", f, 52);
    title.setFillColor(sf::Color::White);
    title.setOutlineColor(sf::Color::Black);
    title.setOutlineThickness(3.f);
    title.setPosition(400 - title.getGlobalBounds().width / 2.f, 40);
    window.draw(title);

    const char* lines[] = {
        "- Intercambia piezas adyacentes para formar lineas de 3 o mas.",
        "- T de 4: aparece la Brocha. Al usarla, las piezas del color elegido puntuan x2 durante 5s.",
        "- Linea de 5: aparece la Arcoiris. Arcoiris + color: elimina todas de ese color.",
        "- Arcoiris + Arcoiris: limpia todo el tablero.",
        "- Hard Mode: no aparecen especiales. Se desbloquea por nivel con tus records.",
        "- Teclas: ESC para salir, R para reroll, Click para seleccionar/intercambiar.",
    };
    float y = 140.f;
    for (auto s : lines) {
        sf::Text t(s, f, 28);
        t.setFillColor(sf::Color(230, 230, 230));
        t.setOutlineColor(sf::Color::Black);
        t.setOutlineThickness(2.f);
        t.setPosition(60, y);
        y += 44;
        window.draw(t);
    }

    sf::Text hint("Presiona ENTER o ESC para volver", f, 26);
    hint.setFillColor(sf::Color(255, 255, 200));
    hint.setOutlineColor(sf::Color::Black);
    hint.setOutlineThickness(2.f);
    hint.setPosition(400 - hint.getGlobalBounds().width / 2.f, 560 - hint.getGlobalBounds().height);
    window.draw(hint);
}

// ----------------- MAIN -----------------
int main() {
    std::srand(static_cast<unsigned>(std::time(nullptr)));
    saves.load();

    shapeManager.loadShapes(
        "resources/images/shape1.png",
        "resources/images/shape2.png",
        "resources/images/shape3.png",
        "resources/images/shape4.png",
        "resources/images/shape5.png"
    );
    iceShape.setShape(TYPE_ICE);
    iceShape.setShapeTexture("resources/images/iceShape.png");
    brush.setShapeTexture("resources/images/brush.png");
    rainbowShape.setShape(TYPE_RAINBOW);
    rainbowShape.setShapeTexture("resources/images/rainbowShape.png");
    mirrorShape.setShape(TYPE_MIRROR);
    mirrorShape.setShapeTexture("resources/images/mirrorShape.png");

    menu.setBackground();

    while (window.isOpen()) {
        sf::Event e;
        while (window.pollEvent(e)) {
            if (e.type == sf::Event::Closed) window.close();

            if (screenState == MENU) {
                handleMenuEvent(e);
                if (currentMenuMusic == -1 || musicController.getMenuMusic(currentMenuMusic).getStatus() != sf::SoundSource::Playing) {
                    currentMenuMusic = std::rand() % 3; musicController.playMenuSound(currentMenuMusic);
                }
            }
            else if (screenState == LEVEL_SELECTOR) {
                handleLevelSelectorEvent(e);
                if (currentMenuMusic == -1 || musicController.getMenuMusic(currentMenuMusic).getStatus() != sf::SoundSource::Playing) {
                    currentMenuMusic = std::rand() % 3; musicController.playMenuSound(currentMenuMusic);
                }
            }
            else if (screenState == GAME) {
                if (e.type == sf::Event::MouseButtonPressed && e.mouseButton.button == sf::Mouse::Left) {
                    processMouseClickGameLoop();
                }
                if (sf::Keyboard::isKeyPressed(sf::Keyboard::Escape)) {
                    screenState = MENU;
                    if (currentInGameMusic != -1) {
                        musicController.stopInGameSound(currentInGameMusic);
                        currentInGameMusic = -1;
                        inGameMusicStarted = false;
                    }
                    musicController.playSFX(0);
                }
                if (e.type == sf::Event::KeyPressed && e.key.code == sf::Keyboard::R) {
                    if (board && moves > 0) {
                        board->reRoll();
                        musicController.playSFX(0); // optional SFX
                        specialCell = sf::Vector2i(-1, -1);
                        firstClick = true;
                    } else {
                        musicController.playSFX(4); // optional "invalid" SFX
                    }
                }
            }
            else if (screenState == LOSE) {
                handleLoseEvent(e);
            }
            else if (screenState == HOWTO) {
                handleHowToEvent(e);
            }
        }

        const float dt = frameClock.restart().asSeconds();
        if (board) { board->setTimerEnabled(screenState == GAME); board->updateFalling(dt); }
        brush.update(dt);
        rainbowShape.update(dt);
        mirrorShape.update(dt);

        if (screenState == GAME) {
            if (board) {
                if (!timeUpHandled && board->isTimeUp()) {
                    timeUpHandled = true;
                    board->stopTimer();
                    goToLoseAndSave();
                }
                if (!board->isTimerActive() && moves <= 0) {
                    goToLoseAndSave();
                }
            }
            if (!inGameMusicStarted) {
                if (currentMenuMusic != -1) {
                    musicController.stopMenuSound(currentMenuMusic);
                    currentMenuMusic = -1;
                }
                currentInGameMusic = std::rand() % 3;
                musicController.playInGameSound(currentInGameMusic);
                inGameMusicStarted = true;
            }
        }

        window.clear();
        if (screenState == MENU) {
            menu.displayBackground(window);
            menu.drawTitleScreen(window);

            if (overlayMsgTime > 0.f) {
                overlayMsgTime -= dt;
                sf::Font f; f.loadFromFile("resources/fonts/panicko.ttf");
                sf::Text msg(overlayMsg, f, 28);
                msg.setFillColor(sf::Color::White);
                msg.setOutlineColor(sf::Color::Black);
                msg.setOutlineThickness(2.f);
                float x = window.getSize().x * 0.5f - msg.getGlobalBounds().width * 0.5f;
                msg.setPosition(x, 560.f);
                window.draw(msg);
            }
        }
        else if (screenState == LEVEL_SELECTOR) {
            menu.displayBackground(window);
            menu.drawLevelSelector(window, hardMode);

            sf::Font f; f.loadFromFile("resources/fonts/panicko.ttf");
            bool unlocked = isHardUnlocked(menu.getSelectedLevel());
            sf::Text hardTxt(std::string("Hard Mode: ") + (hardMode ? "ON" : "OFF") + (unlocked ? "" : " (LOCKED)"), f, 32);
            hardTxt.setFillColor(unlocked ? (hardMode ? sf::Color(255, 80, 80) : sf::Color(220, 220, 220)) : sf::Color(160, 160, 160));
            hardTxt.setOutlineColor(sf::Color::Black);
            hardTxt.setOutlineThickness(2.f);
            hardTxt.setPosition(window.getSize().x * 0.5f - hardTxt.getGlobalBounds().width * 0.5f, 24.f);
            window.draw(hardTxt);

            if (!unlocked) {
                sf::Text req("Necesitas " + std::to_string(hardThresholdForLevel(menu.getSelectedLevel())) + " pts en este nivel", f, 24);
                req.setFillColor(sf::Color(255, 80, 80));
                req.setOutlineColor(sf::Color::Black);
                req.setOutlineThickness(2.f);
                req.setPosition(window.getSize().x * 0.5f - req.getGlobalBounds().width * 0.5f, 64.f);
                window.draw(req);
            }

            if (overlayMsgTime > 0.f) {
                overlayMsgTime -= dt;
                float aF = std::max(0.f, std::min(1.f, overlayMsgTime / 1.0f));
                sf::Uint8 a = static_cast<sf::Uint8>(200 * aF);
                sf::Font ff; ff.loadFromFile("resources/fonts/panicko.ttf");
                sf::Text msg(overlayMsg, ff, 36);
                msg.setFillColor(sf::Color(255, 60, 60, 255));
                msg.setOutlineColor(sf::Color::Black);
                msg.setOutlineThickness(3.f);
                float mx = window.getSize().x * 0.5f - msg.getGlobalBounds().width * 0.5f;
                float my = window.getSize().y * 0.5f - msg.getGlobalBounds().height * 0.5f;
                sf::RectangleShape panel(sf::Vector2f(msg.getGlobalBounds().width + 40, msg.getGlobalBounds().height + 30));
                panel.setPosition(mx - 20, my - 10);
                panel.setFillColor(sf::Color(20, 20, 20, a));
                window.draw(panel);
                msg.setPosition(mx, my);
                window.draw(msg);
            }
        }
        else if (screenState == GAME) {
            if (board) {
                bool anyFalling = board->isAnyPieceFalling();
                if (!anyFalling && board->checkMatches()) {
                    musicController.playSFX(3);
                    if (!hardMode) spawnBrushIfT4(*board, brush);
                    detectFiveLineAndSpawnRainbow(*board);
                    applyIceSpecial(*board, iceShape, 1);
                    applyRainbowBonusBeforeClear(*board, brush);
                    board->clearMatches();
                    board->dropCells();
                    board->dampenCombos();
                }

                board->setBackground();
                board->displayBackground(window);

                const float t = timeClock.getElapsedTime().asSeconds();

                for (int i = 0; i < 8; ++i) {
                    for (int j = 0; j < 8; ++j) {
                        int v = board->getCell(i, j);
                        if (v == -1) continue;
                        if (v == TYPE_BRUSH) {
                            brush.drawShape(window, j * 75, i * 75, 255);
                        }
                        else if (v == TYPE_RAINBOW) {
                            rainbowShape.drawShape(window, j * 75, i * 75, 255);
                        }
                        else if (v == TYPE_MIRROR) {
                            mirrorShape.drawShape(window, j * 75, i * 75, 255);
                        }
                        else {
                            shapeManager.drawShape(window, v, j * 75, i * 75, 255, specialCell, t);
                        }
                    }
                }

                drawIceOverlay(window, *board, iceShape, 75);
                brush.drawOverlay(window, *board, 75);
                mirrorShape.drawOverlay(window, 75); // <- show mirror animation overlay (if animating)

                board->drawFalling(shapeManager, window);
                board->drawText(window, moves);
            }
        }
        else if (screenState == LOSE) {
            menu.displayBackground(window);
            int finalScore = board ? board->getPuntuation() : 0;
			menu.drawLoseScreen(window, finalScore, saves.getTop3(levelPlayed), levelPlayed );
            if (currentMenuMusic == -1 || musicController.getMenuMusic(currentMenuMusic).getStatus() != sf::SoundSource::Playing) {
                currentMenuMusic = std::rand() % 3; musicController.playMenuSound(currentMenuMusic);
            }
        }
        else if (screenState == HOWTO) {
            drawHowTo();
        }

        window.display();
    }

    delete board;
    return 0;
}
