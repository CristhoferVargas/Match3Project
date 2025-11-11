#include <iostream>
#include <SFML/Graphics.hpp>
#include <cstdlib>
#include <ctime>
#include "GameController.h"
#include "GameBoard.h"
#include "Shapes.h"
#include "Music.h"
#include "SpecialShapes.h"
#include "IceShape.h"
#include "BrushShape.h"
#include "RainbowShape.h"

using namespace std;

static void applyIceSpecial(GameBoard& board, IceShape& ice, int addPerHit)
{
    for (int r = 0; r < 8; ++r) {
        for (int c = 0; c < 8; ++c) {
            if (board.getCell(r, c) != ice.getShapeType()) { continue; }
            bool adj =
                (r > 0 && board.getMatches(r - 1, c)) ||
                (r < 7 && board.getMatches(r + 1, c)) ||
                (c > 0 && board.getMatches(r, c - 1)) ||
                (c < 7 && board.getMatches(r, c + 1));
            if (adj) { ice.doSpecialEffect(c, r, addPerHit); }
        }
    }
    for (int r = 0; r < 8; ++r) {
        for (int c = 0; c < 8; ++c) {
            if (ice.getHealth(c, r) > 2) { board.setMatch(r, c, true); }
        }
    }
}

static void drawIceOverlay(sf::RenderWindow& window, GameBoard& board, IceShape& ice, int cellSize = 75)
{
    for (int r = 0; r < 8; ++r) {
        for (int c = 0; c < 8; ++c) {
            if (board.getCell(r, c) != ice.getShapeType()) { continue; }
            int h = ice.getHealth(c, r);
            int a = 255 - 80 * h;
            if (a < 0) { a = 0; }
            ice.drawShape(window, c * cellSize, r * cellSize, static_cast<sf::Uint8>(a));
        }
    }
}

int areInScreen = 0;
sf::Vector2i click1;
sf::Vector2i click2;
bool firstClick = true;
int moves = 20;
int addedMoves = 12;
int addedMinLimit = 250;
int addedMaxLimit = 750;
int roundsPlayed = 0;

sf::Clock frameClock;
sf::Clock timeClock;
bool timeUpHandled = false;

sf::RenderWindow window(sf::VideoMode(800, 600), "Match 3 Game Menu");
GameController menu(window.getSize().x, window.getSize().y);
GameBoard* board = nullptr;
Shapes shapeManager;
Music musicController;
IceShape iceShape(5);
BrushShape brush(7);
RainbowShape rainbow(6);

int currentMenuMusic = -1;
int currentInGameMusic = -1;
bool inGameMusicStarted = false;
sf::Vector2i specialCell(-1, -1);

bool level4Mode = false;
int level4TargetScore = 0;
int level4InitialMoves = 0;

static void handleLevel4ScoreReached()
{
    if (!level4Mode || board == nullptr) { return; }
    int score = board->getPuntuation();
    if (level4TargetScore > 0 && score >= level4TargetScore)
    {
        int addMoves = (std::rand() % addedMoves) + 5;
        moves += addMoves;
        int increase = (std::rand() % (addedMaxLimit - addedMinLimit + 1)) + addedMinLimit;
        level4TargetScore += increase;
        if (level4TargetScore <= score) { level4TargetScore = score + 1; }
        if (board) { board->setScoreToAchieve(level4TargetScore); }
        roundsPlayed++;
        if (roundsPlayed <= 5) {
            addedMoves -= 1;
            addedMaxLimit += addedMaxLimit / 10;
            addedMinLimit += addedMinLimit / 10;
            cout << "Level 4: Round " << roundsPlayed << " completed. Next minumun limit: " << addedMinLimit
                << " maximun: " << addedMaxLimit << " max moves: " << addedMoves << endl;
        }
    }
}

static bool spawnBrushIfT4(GameBoard& board, BrushShape& brush)
{
    for (int r = 0; r < 8; ++r) {
        for (int c = 0; c < 8; ++c) {
            int v = board.getCell(r, c);
            if (v < 0 || v == brush.getShapeType()) continue;

            bool u = (r > 1 && board.getCell(r - 1, c) == v && board.getCell(r - 2, c) == v);
            bool d = (r < 6 && board.getCell(r + 1, c) == v && board.getCell(r + 2, c) == v);
            bool l = (c > 1 && board.getCell(r, c - 1) == v && board.getCell(r, c - 2) == v);
            bool rgt = (c < 6 && board.getCell(r, c + 1) == v && board.getCell(r, c + 2) == v);

            if (u && c > 0 && board.getCell(r - 1, c - 1) == v) { int cr = r - 1, cc = c; board.setCell(cr, cc, brush.getShapeType()); board.setMatch(cr, cc, false); return true; }
            if (u && c < 7 && board.getCell(r - 1, c + 1) == v) { int cr = r - 1, cc = c; board.setCell(cr, cc, brush.getShapeType()); board.setMatch(cr, cc, false); return true; }
            if (d && c > 0 && board.getCell(r + 1, c - 1) == v) { int cr = r + 1, cc = c; board.setCell(cr, cc, brush.getShapeType()); board.setMatch(cr, cc, false); return true; }
            if (d && c < 7 && board.getCell(r + 1, c + 1) == v) { int cr = r + 1, cc = c; board.setCell(cr, cc, brush.getShapeType()); board.setMatch(cr, cc, false); return true; }
            if (l && r > 0 && board.getCell(r - 1, c - 1) == v) { int cr = r, cc = c - 1; board.setCell(cr, cc, brush.getShapeType()); board.setMatch(cr, cc, false); return true; }
            if (l && r < 7 && board.getCell(r + 1, c - 1) == v) { int cr = r, cc = c - 1; board.setCell(cr, cc, brush.getShapeType()); board.setMatch(cr, cc, false); return true; }
            if (rgt && r > 0 && board.getCell(r - 1, c + 1) == v) { int cr = r, cc = c + 1; board.setCell(cr, cc, brush.getShapeType()); board.setMatch(cr, cc, false); return true; }
            if (rgt && r < 7 && board.getCell(r + 1, c + 1) == v) { int cr = r, cc = c + 1; board.setCell(cr, cc, brush.getShapeType()); board.setMatch(cr, cc, false); return true; }
        }
    }
    return false;
}

static bool spawnRainbowIf5(GameBoard& board, RainbowShape& rb)
{
    int rs = rb.getShapeType();
    for (int r = 0; r < 8; ++r) {
        for (int c = 0; c <= 3; ++c) {
            int v = board.getCell(r, c);
            if (v < 0 || v == rs) continue;
            if (board.getCell(r, c + 1) == v &&
                board.getCell(r, c + 2) == v &&
                board.getCell(r, c + 3) == v &&
                board.getCell(r, c + 4) == v &&
                board.getMatches(r, c) &&
                board.getMatches(r, c + 1) &&
                board.getMatches(r, c + 2) &&
                board.getMatches(r, c + 3) &&
                board.getMatches(r, c + 4)) {
                int cc = c + 2;
                board.setCell(r, cc, rs);
                board.setMatch(r, cc, false);
                return true;
            }
        }
    }
    for (int c = 0; c < 8; ++c) {
        for (int r = 0; r <= 3; ++r) {
            int v = board.getCell(r, c);
            if (v < 0 || v == rs) continue;
            if (board.getCell(r + 1, c) == v &&
                board.getCell(r + 2, c) == v &&
                board.getCell(r + 3, c) == v &&
                board.getCell(r + 4, c) == v &&
                board.getMatches(r, c) &&
                board.getMatches(r + 1, c) &&
                board.getMatches(r + 2, c) &&
                board.getMatches(r + 3, c) &&
                board.getMatches(r + 4, c)) {
                int rr = r + 2;
                board.setCell(rr, c, rs);
                board.setMatch(rr, c, false);
                return true;
            }
        }
    }
    return false;
}

static void spawnRandomBrushes(GameBoard& board, BrushShape& brush, int count)
{
    int placed = 0;
    int attempts = 0;
    while (placed < count && attempts < 1000) {
        int r = std::rand() % 8;
        int c = std::rand() % 8;
        int v = board.getCell(r, c);
        if (v >= 0 && v <= 4) {
            board.setCell(r, c, brush.getShapeType());
            board.setMatch(r, c, false);
            placed++;
        }
        attempts++;
    }
}

static void applyRainbowBonusBeforeClear(GameBoard& board, BrushShape& rb)
{
    if (!rb.isActive()) { return; }
    int t = rb.getBuffType();
    if (t < 0) { return; }
    int count = 0;
    for (int i = 0; i < 8; ++i) {
        for (int j = 0; j < 8; ++j) {
            if (board.getMatches(i, j) && board.getCell(i, j) == t) { count++; }
        }
    }
    if (count > 0) { board.setPuntuation(board.getPuntuation() + 10 * count); }
}

void handleMenuSelection(int selectedIndex) {
    if (selectedIndex == 0) {
        areInScreen = 1;
        if (board) { board->reRoll(); }
        musicController.playSFX(0);
    }
    else if (selectedIndex == 2) {
        window.close();
    }
}

void menuController(sf::Event ev)
{
    if (ev.type != sf::Event::KeyPressed) { return; }
    auto code = ev.key.code;
    if (code == sf::Keyboard::Up || code == sf::Keyboard::W) { menu.moveUp(false); musicController.playSFX(1); return; }
    if (code == sf::Keyboard::Down || code == sf::Keyboard::S) { menu.moveDown(false); musicController.playSFX(1); return; }
    if (code == sf::Keyboard::Return || code == sf::Keyboard::Space) { handleMenuSelection(menu.getSelectedItemIndex()); return; }
    if (code == sf::Keyboard::Escape) { window.close(); return; }
}

void levelSelectorController(sf::Event ev)
{
    if (ev.type != sf::Event::KeyPressed) { return; }
    auto code = ev.key.code;
    if (code == sf::Keyboard::Up || code == sf::Keyboard::W) { menu.moveUp(false); musicController.playSFX(1); return; }
    if (code == sf::Keyboard::Down || code == sf::Keyboard::S) { menu.moveDown(false); musicController.playSFX(1); return; }
    if (code == sf::Keyboard::Right || code == sf::Keyboard::D) { menu.moveRight(); musicController.playSFX(1); return; }
    if (code == sf::Keyboard::Left || code == sf::Keyboard::A) { menu.moveLeft(); musicController.playSFX(1); return; }

    if (code == sf::Keyboard::Return || code == sf::Keyboard::Space) {
        int selectedItem = menu.getSelectedItemIndex();
        int level = menu.getSelectedLevel();
        if (selectedItem == 2) {
            areInScreen = 0;
            musicController.playSFX(0);
            return;
        }
        if (level >= 1) {
            areInScreen = 2;
            musicController.stopMenuSound(currentMenuMusic);
            currentMenuMusic = -1;
            inGameMusicStarted = false;

            delete board;
            board = new GameBoard(level);
            board->reRoll();
            board->setPuntuation(0);

            level4Mode = false;
            level4TargetScore = 0;
            level4InitialMoves = 0;

            moves = 20;
            timeUpHandled = false;

            if (selectedItem == 1 && level == 2) { board->startTimer(90); }
            if (selectedItem == 1 && level == 3) { board->startTimer(10); }

            if (selectedItem == 1 && level == 4) {
                roundsPlayed = 0;
                addedMaxLimit = 750;
                addedMinLimit = 250;
                addedMoves = 12;
                level4Mode = true;
                int lvl4Moves = (std::rand() % 13) + 3;
                moves = lvl4Moves;
                level4InitialMoves = lvl4Moves;
                board->setMovesLimit(moves);
                int targetIncrement = (std::rand() % (750 - 250 + 1)) + 250;
                level4TargetScore += targetIncrement;
                board->setScoreToAchieve(level4TargetScore);
            }

            iceShape.setShape(5);
            iceShape.setShapeTexture("resources/images/iceShape.png");
            iceShape.resetHealth();

            musicController.playSFX(0);
            return;
        }
        return;
    }

    if (code == sf::Keyboard::Escape) { areInScreen = 0; musicController.playSFX(0); return; }
}

bool areAdjacent(sf::Vector2i a, sf::Vector2i b) {
    int dx = abs(a.x - b.x), dy = abs(a.y - b.y);
    return (dx + dy == 1);
}

void handleMouseClick(sf::Event& event) {
    if (event.type != sf::Event::MouseButtonPressed || event.mouseButton.button != sf::Mouse::Left) { return; }
    if (firstClick) {
        click1 = sf::Mouse::getPosition(window);
        firstClick = false;
        specialCell = sf::Vector2i(click1.x / 75, click1.y / 75);
    }
    else {
        click2 = sf::Mouse::getPosition(window);
        firstClick = true;
        sf::Vector2i cell1(click1.x / 75, click1.y / 75);
        sf::Vector2i cell2(click2.x / 75, click2.y / 75);
        if (areAdjacent(cell1, cell2)) {
            int t1 = board->getCell(cell1.y, cell1.x);
            int t2 = board->getCell(cell2.y, cell2.x);
            if (t1 == iceShape.getShapeType() || t2 == iceShape.getShapeType()) { musicController.playSFX(4); return; }

            bool hasBrush = (t1 == brush.getShapeType() || t2 == brush.getShapeType());
            bool hasRainbow = (t1 == rainbow.getShapeType() || t2 == rainbow.getShapeType());

            if (hasBrush && hasRainbow) {
                spawnRandomBrushes(*board, brush, 10);
                if (t1 == brush.getShapeType() || t1 == rainbow.getShapeType())
                    board->setCell(cell1.y, cell1.x, -1);
                if (t2 == brush.getShapeType() || t2 == rainbow.getShapeType())
                    board->setCell(cell2.y, cell2.x, -1);
                musicController.playSFX(3);
                board->clearMatches();
                board->dropCells();
                board->dampenCombos();
                handleLevel4ScoreReached();
                specialCell = sf::Vector2i(-1, -1);
                click1 = sf::Vector2i(-1, -1);
                click2 = sf::Vector2i(-1, -1);
                return;
            }

            if (hasBrush) {
                int brR = (t1 == brush.getShapeType()) ? cell1.y : cell2.y;
                int brC = (t1 == brush.getShapeType()) ? cell1.x : cell2.x;
                int target = (t1 == brush.getShapeType()) ? t2 : t1;
                if (target >= 0) {
                    brush.trigger(target, 5.0f);
                    musicController.playSFX(3);
                    board->setCell(brR, brC, -1);
                    board->dropCells();
                }
                specialCell = sf::Vector2i(-1, -1);
                click1 = sf::Vector2i(-1, -1);
                click2 = sf::Vector2i(-1, -1);
                return;
            }

            if (hasRainbow) {
                bool both = (t1 == rainbow.getShapeType() && t2 == rainbow.getShapeType());
                if (both) {
                    rainbow.doBoardBomb(*board);
                }
                else {
                    int target = (t1 == rainbow.getShapeType()) ? t2 : t1;
                    rainbow.doColorBomb(*board, target);
                }
                if (t1 == rainbow.getShapeType()) board->setCell(cell1.y, cell1.x, -1);
                if (t2 == rainbow.getShapeType()) board->setCell(cell2.y, cell2.x, -1);
                musicController.playSFX(3);
                board->clearMatches();
                board->dropCells();
                board->dampenCombos();
                handleLevel4ScoreReached();
                specialCell = sf::Vector2i(-1, -1);
                click1 = sf::Vector2i(-1, -1);
                click2 = sf::Vector2i(-1, -1);
                return;
            }

            board->swapCells(cell1.y, cell1.x, cell2.y, cell2.x);
            if (board->checkMatches()) {
                if (level4Mode) { board->addTime(2.0f); }
                applyIceSpecial(*board, iceShape, 1);
                spawnRainbowIf5(*board, rainbow);
                spawnBrushIfT4(*board, brush);
                applyRainbowBonusBeforeClear(*board, brush);
                board->clearMatches();
                board->dropCells();
                board->dampenCombos();
                handleLevel4ScoreReached();
            }
            else {
                board->swapCells(cell1.y, cell1.x, cell2.y, cell2.x);
                if (menu.getSelectedLevel() == 3 && board->isTimerActive()) { board->addTime(-1.0f); }
            }
        }
        specialCell = sf::Vector2i(-1, -1);
        click1 = sf::Vector2i(-1, -1);
        click2 = sf::Vector2i(-1, -1);
    }
}

void processMouseClickGameLoop() {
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
    if (areAdjacent(cell1, cell2)) {
        int t1 = board->getCell(cell1.y, cell1.x);
        int t2 = board->getCell(cell2.y, cell2.x);
        if (t1 == iceShape.getShapeType() || t2 == iceShape.getShapeType()) { musicController.playSFX(4); specialCell = sf::Vector2i(-1, -1); return; }

        bool hasBrush = (t1 == brush.getShapeType() || t2 == brush.getShapeType());
        bool hasRainbow = (t1 == rainbow.getShapeType() || t2 == rainbow.getShapeType());

        if (hasBrush && hasRainbow) {
            spawnRandomBrushes(*board, brush, 10);
            if (t1 == brush.getShapeType() || t1 == rainbow.getShapeType())
                board->setCell(cell1.y, cell1.x, -1);
            if (t2 == brush.getShapeType() || t2 == rainbow.getShapeType())
                board->setCell(cell2.y, cell2.x, -1);
            musicController.playSFX(3);
            board->clearMatches();
            board->dropCells();
            board->dampenCombos();
            handleLevel4ScoreReached();
            specialCell = sf::Vector2i(-1, -1);
            click1 = sf::Vector2i(-1, -1);
            click2 = sf::Vector2i(-1, -1);
            return;
        }

        if (hasBrush) {
            int brR = (t1 == brush.getShapeType()) ? cell1.y : cell2.y;
            int brC = (t1 == brush.getShapeType()) ? cell1.x : cell2.x;
            int target = (t1 == brush.getShapeType()) ? t2 : t1;
            if (target >= 0) {
                brush.trigger(target, 5.0f);
                musicController.playSFX(3);
                board->setCell(brR, brC, -1);
                board->dropCells();
            }
            specialCell = sf::Vector2i(-1, -1);
            click1 = sf::Vector2i(-1, -1);
            click2 = sf::Vector2i(-1, -1);
            return;
        }

        if (hasRainbow) {
            bool both = (t1 == rainbow.getShapeType() && t2 == rainbow.getShapeType());
            if (both) {
                rainbow.doBoardBomb(*board);
            }
            else {
                int target = (t1 == rainbow.getShapeType()) ? t2 : t1;
                rainbow.doColorBomb(*board, target);
            }
            if (t1 == rainbow.getShapeType()) board->setCell(cell1.y, cell1.x, -1);
            if (t2 == rainbow.getShapeType()) board->setCell(cell2.y, cell2.x, -1);
            musicController.playSFX(3);
            board->clearMatches();
            board->dropCells();
            board->dampenCombos();
            handleLevel4ScoreReached();
            specialCell = sf::Vector2i(-1, -1);
            click1 = sf::Vector2i(-1, -1);
            click2 = sf::Vector2i(-1, -1);
            return;
        }

        board->swapCells(cell1.y, cell1.x, cell2.y, cell2.x);
        if (board->checkMatches()) {
            if (!board->isTimerActive()) { moves--; }
            if (menu.getSelectedLevel() == 3) { board->addTime(2.0f); }
            musicController.playSFX(3);
            applyIceSpecial(*board, iceShape, 1);
            spawnRainbowIf5(*board, rainbow);
            spawnBrushIfT4(*board, brush);
            applyRainbowBonusBeforeClear(*board, brush);
            board->clearMatches();
            board->dropCells();
            board->dampenCombos();
            handleLevel4ScoreReached();
        }
        else {
            board->swapCells(cell1.y, cell1.x, cell2.y, cell2.x);
            if (menu.getSelectedLevel() == 3 && board->isTimerActive()) { board->addTime(-1.0f); }
            musicController.playSFX(4);
        }
    }
    else {
        musicController.playSFX(4);
    }
    specialCell = sf::Vector2i(-1, -1);
    click1 = sf::Vector2i(-1, -1);
    click2 = sf::Vector2i(-1, -1);
}

void gameLoop()
{
    while (areInScreen == 2)
    {
        sf::Event event;
        while (window.pollEvent(event))
        {
            if (event.type == sf::Event::Closed) { window.close(); continue; }
            if (moves == 0) { areInScreen = 3; continue; }
            musicController.stopMenuSound(currentMenuMusic); currentMenuMusic = -1;
            if (sf::Keyboard::isKeyPressed(sf::Keyboard::R) && moves > 0) { board->reRoll(); iceShape.resetHealth(); }
            if (!inGameMusicStarted) {
                currentInGameMusic = rand() % 3;
                musicController.playInGameSound(currentInGameMusic);
                inGameMusicStarted = true;
            }
            if (sf::Keyboard::isKeyPressed(sf::Keyboard::Escape)) {
                areInScreen = 0;
                musicController.stopInGameSound(currentInGameMusic);
                currentInGameMusic = -1;
                inGameMusicStarted = false;
                continue;
            }
            if (event.type == sf::Event::MouseButtonPressed && event.mouseButton.button == sf::Mouse::Left) {
                processMouseClickGameLoop();
            }
        }

        window.clear();

        bool anyFalling = board->isAnyPieceFalling();
        if (!anyFalling && board && board->checkMatches()) {
            if (menu.getSelectedLevel() == 3) { board->addTime(2.0f); }
            musicController.playSFX(3);
            applyIceSpecial(*board, iceShape, 1);
            spawnRainbowIf5(*board, rainbow);
            spawnBrushIfT4(*board, brush);
            applyRainbowBonusBeforeClear(*board, brush);
            board->clearMatches();
            board->dropCells();
            board->dampenCombos();
            handleLevel4ScoreReached();
        }

        board->setBackground();
        board->displayBackground(window);

        const float dt = frameClock.restart().asSeconds();
        if (board) { board->setTimerEnabled(areInScreen == 2); }
        if (board) { board->updateFalling(dt); }
        brush.update(dt);

        if (!timeUpHandled && board && board->isTimeUp()) {
            timeUpHandled = true;
            board->stopTimer();
            areInScreen = 3;
            continue;
        }

        for (int i = 0; i < 8; ++i) {
            for (int j = 0; j < 8; ++j) {
                int v = board->getCell(i, j);
                if (v != -1) {
                    shapeManager.drawShape(window, v, j * 75, i * 75);
                }
            }
        }

        for (int i = 0; i < 8; ++i) {
            for (int j = 0; j < 8; ++j) {
                if (board->getCell(i, j) == brush.getShapeType()) {
                    brush.drawShape(window, j * 75, i * 75);
                }
                if (board->getCell(i, j) == rainbow.getShapeType()) {
                    float shakeX = 0.f;
                    float shakeY = 0.f;
                    if (specialCell.x == j && specialCell.y == i) {
                        float tt = timeClock.getElapsedTime().asSeconds();
                        shakeX = std::sin(tt * 40.f) * 3.f;
                        shakeY = std::cos(tt * 37.f) * 3.f;
                    }
                    rainbow.drawShape(window, j * 75 + static_cast<int>(shakeX), i * 75 + static_cast<int>(shakeY));
                }
            }
        }

        drawIceOverlay(window, *board, iceShape, 75);
        brush.drawOverlay(window, *board, 75);

        board->drawFalling(shapeManager, window);
        board->drawText(window, moves);

        window.display();
    }
}

void loseMenuController(sf::Event ev)
{
    if (ev.type != sf::Event::KeyPressed) { return; }
    auto code = ev.key.code;
    if (code == sf::Keyboard::Up || code == sf::Keyboard::isKeyPressed(sf::Keyboard::W)) { menu.moveUp(true); musicController.playSFX(1); return; }
    if (code == sf::Keyboard::Down || code == sf::Keyboard::isKeyPressed(sf::Keyboard::S)) { menu.moveDown(true); musicController.playSFX(1); return; }
    if (code == sf::Keyboard::Return || code == sf::Keyboard::Space) {
        int selected = menu.getSelectedItemIndex();
        if (selected == 2) {
            areInScreen = 2;
            if (board) {
                board->reRoll();
                iceShape.resetHealth();
                board->setPuntuation(0);
                int level = menu.getSelectedLevel();
                if (level == 2) { board->startTimer(120); moves = 0; }
                else { moves = 20; board->stopTimer(); }
                timeUpHandled = false;
                if (level == 4) {
                    level4Mode = true;
                    level4InitialMoves = (std::rand() % 13) + 3;
                    moves = level4InitialMoves;
                    int targetIncrement = (std::rand() % (750 - 250 + 1)) + 250;
                    level4TargetScore += targetIncrement;
                    if (board) { board->setScoreToAchieve(level4TargetScore); }
                }
                else {
                    level4Mode = false;
                    level4TargetScore = 0;
                    level4InitialMoves = 0;
                }
            }
            musicController.playSFX(0);
        }
        return;
    }
    if (code == sf::Keyboard::Escape) {
        areInScreen = 0; musicController.stopInGameSound(currentInGameMusic);
        currentInGameMusic = -1; inGameMusicStarted = false; return;
    }
}

int main()
{
    srand((unsigned)time(NULL));
    int randomSeed = rand() % 5;

    iceShape.setShape(5);
    iceShape.setShapeTexture("resources/images/iceShape.png");
    brush.setShapeTexture("resources/images/brush.png");
    rainbow.setShapeTexture("resources/images/rainbowShape.png");

    shapeManager.loadShapes(
        "resources/images/shape1.png",
        "resources/images/shape2.png",
        "resources/images/shape3.png",
        "resources/images/shape4.png",
        "resources/images/shape5.png"
    );
    menu.setBackground();

    board = new GameBoard(randomSeed);
    timeUpHandled = false;

    while (window.isOpen())
    {
        sf::Event event;
        while (window.pollEvent(event))
        {
            if (event.type == sf::Event::Closed) { window.close(); }

            if (areInScreen == 0) {
                menuController(event);
                if (currentMenuMusic == -1 || musicController.getMenuMusic(currentMenuMusic).getStatus() != sf::SoundSource::Status::Playing) {
                    currentMenuMusic = rand() % 3; musicController.playMenuSound(currentMenuMusic);
                }
            }
            else if (areInScreen == 1) {
                levelSelectorController(event);
                if (currentMenuMusic == -1 || musicController.getMenuMusic(currentMenuMusic).getStatus() != sf::SoundSource::Status::Playing) {
                    currentMenuMusic = rand() % 3; musicController.playMenuSound(currentMenuMusic);
                }
            }
            else if (areInScreen == 2) {
                if (moves == 0) { areInScreen = 3; }
                musicController.stopMenuSound(currentMenuMusic); currentMenuMusic = -1;

                if (sf::Keyboard::isKeyPressed(sf::Keyboard::R)) {
                    if (moves > 0) { board->reRoll(); iceShape.resetHealth(); }
                }

                if (!inGameMusicStarted) {
                    currentInGameMusic = rand() % 3; musicController.playInGameSound(currentInGameMusic); inGameMusicStarted = true;
                }

                if (sf::Keyboard::isKeyPressed(sf::Keyboard::Escape)) {
                    areInScreen = 0; musicController.stopInGameSound(currentInGameMusic);
                    currentInGameMusic = -1; inGameMusicStarted = false;
                }

                if (sf::Keyboard::isKeyPressed(sf::Keyboard::Y)) { areInScreen = 3; }

                if (event.type == sf::Event::MouseButtonPressed && event.mouseButton.button == sf::Mouse::Left) {
                    processMouseClickGameLoop();
                }
            }
            else if (areInScreen == 3) {
                loseMenuController(event);
                if (sf::Keyboard::isKeyPressed(sf::Keyboard::Escape)) {
                    areInScreen = 0; musicController.stopInGameSound(currentInGameMusic);
                    currentInGameMusic = -1; inGameMusicStarted = false;
                }
            }
        }

        const float dt = frameClock.restart().asSeconds();
        if (board) { board->setTimerEnabled(areInScreen == 2); }
        if (board) { board->updateFalling(dt); }
        brush.update(dt);

        if (!timeUpHandled && board && board->isTimeUp()) {
            timeUpHandled = true;
            board->stopTimer();
            areInScreen = 3;
            continue;
        }

        window.clear();
        if (areInScreen == 0) {
            menu.displayBackground(window);
            menu.drawTittleScreen(window);
        }
        else if (areInScreen == 1) {
            menu.displayBackground(window);
            menu.drawLevelSelector(window);
        }
        else if (areInScreen == 2) {
            bool anyFalling = board ? board->isAnyPieceFalling() : false;
            if (!anyFalling && board && board->checkMatches()) {
                if (menu.getSelectedLevel() == 3) { board->addTime(1.25f); }
                musicController.playSFX(3);
                applyIceSpecial(*board, iceShape, 1);
                spawnRainbowIf5(*board, rainbow);
                spawnBrushIfT4(*board, brush);
                applyRainbowBonusBeforeClear(*board, brush);
                board->clearMatches();
                board->dropCells();
                board->dampenCombos();
                handleLevel4ScoreReached();
            }

            board->setBackground();
            board->displayBackground(window);

            const float t = timeClock.getElapsedTime().asSeconds();

            for (int i = 0; i < 8; i++) {
                for (int j = 0; j < 8; j++) {
                    int v = board->getCell(i, j);
                    if (v != -1) {
                        shapeManager.drawShape(window, v, j * 75, i * 75, 255, specialCell, t);
                    }
                }
            }

            for (int i = 0; i < 8; i++) {
                for (int j = 0; j < 8; j++) {
                    if (board->getCell(i, j) == brush.getShapeType()) {
                        brush.drawShape(window, j * 75, i * 75);
                    }
                    if (board->getCell(i, j) == rainbow.getShapeType()) {
                        float shakeX = 0.f;
                        float shakeY = 0.f;
                        if (specialCell.x == j && specialCell.y == i) {
                            float tt = timeClock.getElapsedTime().asSeconds();
                            shakeX = std::sin(tt * 40.f) * 3.f;
                            shakeY = std::cos(tt * 37.f) * 3.f;
                        }
                        rainbow.drawShape(window, j * 75 + static_cast<int>(shakeX), i * 75 + static_cast<int>(shakeY));
                    }
                }
            }

            drawIceOverlay(window, *board, iceShape, 75);
            brush.drawOverlay(window, *board, 75);

            board->drawFalling(shapeManager, window);
            board->drawText(window, moves);
        }
        else if (areInScreen == 3) {
            menu.displayBackground(window);
            menu.drawLoseScreen(window, board ? board->getPuntuation() : 0);
        }
        window.display();
    }

    delete board;
    return 0;
}