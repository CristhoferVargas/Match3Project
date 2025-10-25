#include "GameBoard.h"

static int randTypeWeighted(int iceType) {
    int r = std::rand() % 26;
    // NOTE: Always use brackets in for or if statements block
    if (r == 25) return iceType;
    return r / 5;
}

GameBoard::GameBoard(int r)
{
    std::srand(static_cast<unsigned int>(std::time(0)));
    // NOTE: Always use brackets in for or if statements block
    for (int i = 0; i < 8; ++i)
        for (int j = 0; j < 8; ++j) {
            spawned[i][j] = false;
            int value;
            // NOTE: No use do while in this course
            do {
                value = randTypeWeighted(5);
            } while (
                (j >= 2 && value == cells[i][j - 1] && value == cells[i][j - 2]) ||
                (i >= 2 && value == cells[i - 1][j] && value == cells[i - 2][j])
                );
            cells[i][j] = value;
            matches[i][j] = false;
        }
    if (!font.loadFromFile("resources/fonts/panicko.ttf"))
    {
        std::cerr << "Error loading font\n";
    }
    for (int i = 0; i < MAX_NUMBER_OF_ITEMS; i++) {
        text[i].setFont(font);
        text[i].setCharacterSize(45);
        text[i].setFillColor(sf::Color::Blue);
    }
    timeText.setFont(font);
    timeText.setCharacterSize(30);
    timeText.setFillColor(sf::Color::Red);
}

GameBoard::~GameBoard()
{
    if (!font.loadFromFile("resources/fonts/panicko.ttf"))
    {
        // NOTE: Complete this code it is important deal with errors
    }
}
void GameBoard::drawText(sf::RenderWindow& window, int moves)
{
    int width = window.getSize().x;
    int height = window.getSize().y;
    //NOTE: This part was repeated 8 times without change
    if (scoreToAchieve > 0) {
        text[0].setString("Score: \n" + std::to_string(puntuation) + " / " + std::to_string(scoreToAchieve));
    }
    else {
        text[0].setString("Puntuation: \n" + std::to_string(puntuation));
    }
    text[0].setPosition(sf::Vector2f((width / 8) * 7 - text[0].getGlobalBounds().width / 2,
        (height / (MAX_NUMBER_OF_ITEMS + 1) * 1) - width / 8));
    if (scoreToAchieve > 0) {
        text[0].setString("Score: \n" + std::to_string(puntuation) + " / " + std::to_string(scoreToAchieve));
    }
    else {
        text[0].setString("Puntuation: \n" + std::to_string(puntuation));
    }
    text[0].setPosition(sf::Vector2f((width / 8) * 7 - text[0].getGlobalBounds().width / 2,
        (height / (MAX_NUMBER_OF_ITEMS + 1) * 1) - width / 8));
    if (scoreToAchieve > 0) {
        text[0].setString("Score: \n" + std::to_string(puntuation) + " / " + std::to_string(scoreToAchieve));
    }
    else {
        text[0].setString("Puntuation: \n" + std::to_string(puntuation));
    }
    text[0].setPosition(sf::Vector2f((width / 8) * 7 - text[0].getGlobalBounds().width / 2,
        (height / (MAX_NUMBER_OF_ITEMS + 1) * 1) - width / 8));
    if (scoreToAchieve > 0) {
        text[0].setString("Score: \n" + std::to_string(puntuation) + " / " + std::to_string(scoreToAchieve));
    }
    else {
        text[0].setString("Puntuation: \n" + std::to_string(puntuation));
    }
    text[0].setPosition(sf::Vector2f((width / 8) * 7 - text[0].getGlobalBounds().width / 2,
        (height / (MAX_NUMBER_OF_ITEMS + 1) * 1) - width / 8));
    if (scoreToAchieve > 0) {
        text[0].setString("Score: \n" + std::to_string(puntuation) + " / " + std::to_string(scoreToAchieve));
    }
    else {
        text[0].setString("Puntuation: \n" + std::to_string(puntuation));
    }
    text[0].setPosition(sf::Vector2f((width / 8) * 7 - text[0].getGlobalBounds().width / 2,
        (height / (MAX_NUMBER_OF_ITEMS + 1) * 1) - width / 8));
    if (scoreToAchieve > 0) {
        text[0].setString("Score: \n" + std::to_string(puntuation) + " / " + std::to_string(scoreToAchieve));
    }
    else {
        text[0].setString("Puntuation: \n" + std::to_string(puntuation));
    }
    text[0].setPosition(sf::Vector2f((width / 8) * 7 - text[0].getGlobalBounds().width / 2,
        (height / (MAX_NUMBER_OF_ITEMS + 1) * 1) - width / 8));
    if (scoreToAchieve > 0) {
        text[0].setString("Score: \n" + std::to_string(puntuation) + " / " + std::to_string(scoreToAchieve));
    }
    else {
        text[0].setString("Puntuation: \n" + std::to_string(puntuation));
    }
    text[0].setPosition(sf::Vector2f((width / 8) * 7 - text[0].getGlobalBounds().width / 2,
        (height / (MAX_NUMBER_OF_ITEMS + 1) * 1) - width / 8));

    text[1].setPosition(sf::Vector2f((width / 8) * 7 - text[1].getGlobalBounds().width / 2, (height / (MAX_NUMBER_OF_ITEMS + 1) * 2) - width / 8));

    sf::Time remaining = getElapsedTime();
    if (remaining.asSeconds() > 0.0f) {
        int totalSeconds = static_cast<int>(remaining.asSeconds());
        int minutes = totalSeconds / 60;
        int seconds = totalSeconds % 60;
        std::string timeStr = "Time left: \n" + std::to_string(minutes) + ":" + (seconds < 10 ? "0" : "") + std::to_string(seconds);
        text[1].setString(timeStr);
    }
    else {
        text[1].setString("Moves left: \n" + std::to_string(moves));
    }

    text[2].setString("Pres R to \nre-roll");
    text[2].setPosition(sf::Vector2f((width / 8) * 7 - text[2].getGlobalBounds().width / 2, (height / (MAX_NUMBER_OF_ITEMS + 1) * 3) - width / 8));

    for (int i = 0; i < 3; i++) {
        window.draw(text[i]);
    }
}

void GameBoard::reRoll()
{
    const int ICE_TYPE = 5;
    // NOTE: Always use brackets in for or if statements block
    for (int i = 0; i < 8; ++i)
        for (int j = 0; j < 8; ++j) {
            spawned[i][j] = false;
            // NOTE: Code too nested
            if (cells[i][j] == ICE_TYPE) { matches[i][j] = false; continue; }
            int value;
            // NOTE: No use do while in this course
            do {
                value = randTypeWeighted(ICE_TYPE);
            } while (
                (j >= 2 && value == cells[i][j - 1] && value == cells[i][j - 2]) ||
                (i >= 2 && value == cells[i - 1][j] && value == cells[i - 2][j])
                );
            cells[i][j] = value;
            matches[i][j] = false;
        }
}


void GameBoard::printBoard()
{
    for (int i = 0; i < 8; ++i)
    {
        for (int j = 0; j < 8; ++j)
        {
            std::cout << cells[i][j] << " ";
        }
        std::cout << std::endl;
    }
}
bool GameBoard::checkMatches()
{
    // NOTE: Check the correct boolean variables or function names
    bool foundMatch = false;
    for (int i = 0; i < 8; ++i)
    {
        for (int j = 0; j < 6; ++j)
        {
            // NOTE: Code too nested
            if (cells[i][j] == cells[i][j + 1] && cells[i][j] == cells[i][j + 2])
            {
                foundMatch = true;
                matches[i][j] = matches[i][j + 1] = matches[i][j + 2] = true;
                int k = j + 3;
                while (k < 8 && cells[i][k] == cells[i][j])
                {
                    matches[i][k] = true;
                    k++;
                }
            }
        }
    }
    for (int j = 0; j < 8; ++j)
    {
        for (int i = 0; i < 6; ++i)
        {
            // NOTE: Code too nested
            if (cells[i][j] == cells[i + 1][j] && cells[i][j] == cells[i + 2][j])
            {
                foundMatch = true;
                matches[i][j] = matches[i + 1][j] = matches[i + 2][j] = true;
                int k = i + 3;
                while (k < 8 && cells[k][j] == cells[i][j])
                {
                    matches[k][j] = true;
                    k++;
                }
            }
        }
    }
    return foundMatch;
}

void GameBoard::clearMatches()
{
    // NOTE: Always use brackets in for or if statements block
    for (int i = 0; i < 8; ++i)
        for (int j = 0; j < 8; ++j)
    // NOTE: Code too nested
            if (matches[i][j]) {
                cells[i][j] = -1;
                matches[i][j] = false;
                spawned[i][j] = false;
                puntuation += 10;
            }
}


void GameBoard::dropCells() {
    const int ICE_TYPE = 5;
    for (int col = 0; col < 8; ++col) {
        struct Item { int type; int rowFrom; };
        std::vector<Item> items;
        for (int r = 7; r >= 0; --r) {
            // NOTE: Code too nested
            if (cells[r][col] != -1) {
                items.push_back({ cells[r][col], r });
            }
        }

        int writeRow = 7;
        // NOTE: Code statement no used in this course
        for (const auto& it : items) {
            // NOTE: Code too nested
            if (it.rowFrom == writeRow) {
            }
            else {
                startFalling(col, it.rowFrom, writeRow, it.type);
                cells[it.rowFrom][col] = -1;
            }
            --writeRow;
        }

        int holes = writeRow + 1;
        for (int k = 0; k < holes; ++k) {
            int type = randTypeWeighted(ICE_TYPE);
            int rowFrom = -1 - k;
            int rowTo = holes - 1 - k;
            startFalling(col, rowFrom, rowTo, type);
        }
    }
}

void GameBoard::setBackground()
{
    if (!backgroundTexture.loadFromFile("resources/images/inGameBackground.png"))
    {
        // NOTE: Complete this code it is important deal with errors
    }
    backgroundSprite.setTexture(backgroundTexture);
    backgroundSprite.setScale(800.f / backgroundTexture.getSize().x, 600.f / backgroundTexture.getSize().y);
}
void GameBoard::displayBackground(sf::RenderWindow& window)
{
    window.draw(backgroundSprite);
}

void GameBoard::swapCells(int row1, int col1, int row2, int col2)
{
    int temp = cells[row1][col1];
    cells[row1][col1] = cells[row2][col2];
    cells[row2][col2] = temp;
}

bool GameBoard::hasPossibleMoves() {
    for (int i = 0; i < 8; ++i) {
        for (int j = 0; j < 8; ++j) {
            // NOTE: Code too nested
            if (j < 7) {
                swapCells(i, j, i, j + 1);
                if (checkMatches()) {
                    swapCells(i, j, i, j + 1);
                    return true;
                }
                swapCells(i, j, i, j + 1);
            }
            if (i < 7) {
                swapCells(i, j, i + 1, j);
                if (checkMatches()) {
                    swapCells(i, j, i + 1, j);
                    return true;
                }
                swapCells(i, j, i + 1, j);
            }
        }
    }
    return false;
}

void GameBoard::drawFalling(Shapes& shapeManager, sf::RenderWindow& window) {
    for (size_t i = 0; i < fallingPieces.size(); ++i) {
        const FallingPiece& fp = fallingPieces[i];
        if (fp.active) {
            shapeManager.drawShape(window, fp.type, fp.col * 75, static_cast<int>(fp.yAnim),
                255, sf::Vector2i(-1, -1), 0.f);
        }
    }
}

void GameBoard::updateFalling(float deltaTime) {
    const float fallSpeed = 400.f;
    for (auto& fp : fallingPieces) {
        if (!fp.active) continue;
        const float targetY = fp.rowTo * 75.f;
        fp.yAnim += fallSpeed * deltaTime;
        if (fp.yAnim >= targetY) {
            fp.yAnim = targetY;
            cells[fp.rowTo][fp.col] = fp.type;
            spawned[fp.rowTo][fp.col] = (fp.rowFrom < 0);
            fp.active = false;
        }
    }
    fallingPieces.erase(
        std::remove_if(fallingPieces.begin(), fallingPieces.end(),
            [](const FallingPiece& fp) { return !fp.active; }),
        fallingPieces.end()
    );
}



void GameBoard::startFalling(int col, int rowFrom, int rowTo, int type) {
    FallingPiece fp;
    fp.type = type;
    fp.col = col;
    fp.rowFrom = rowFrom;
    fp.rowTo = rowTo;
    fp.yAnim = rowFrom * 75.f;
    fp.active = true;
    fallingPieces.push_back(fp);
}

void GameBoard::updateFallingCells(int row, int col) {
    if (cells[row][col] == EMPTY) return;

    int destRow = row;
    for (int i = row + 1; i < 8; ++i) {
        if (cells[i][col] == EMPTY) destRow = i;
        else break;
    }

    if (destRow > row) {
        startFalling(col, row, destRow, cells[row][col]);
        cells[row][col] = EMPTY;
    }
}

bool GameBoard::isPieceFalling(int x, int y) const {
    // NOTE: Code statement no used in this course
    for (const auto& fp : fallingPieces) {
        // NOTE: Complete this code it is important deal with errors
        if (fp.active && fp.col == x && fp.rowTo == y) return true;
    }
    return false;
}

bool GameBoard::isAnyPieceFalling() const {
    // NOTE: Always use brackets in for or if statements block
    // NOTE: Code statement no used in this course
    for (const auto& fp : fallingPieces)
    // NOTE: Always use brackets in for or if statements block
        if (fp.active) return true;
    return false;
}

void GameBoard::startTimer(int seconds) {
    timeLimit = sf::seconds(static_cast<float>(seconds));
    remainingTime = timeLimit;
    timer.restart();
    timerActive = true;
    timerConfigured = true;
}

void GameBoard::resetTimer() {
    // NOTE: Complete this code it is important deal with errors
    if (!timerConfigured) return;
    remainingTime = timeLimit;
    timer.restart();
    timerActive = true;
}

void GameBoard::stopTimer() {
    // NOTE: Complete this code it is important deal with errors
    if (!timerConfigured) return;
    if (timerActive) {
        sf::Time elapsed = timer.getElapsedTime();
        // NOTE: Always use brackets in for or if statements block
        if (elapsed >= remainingTime) remainingTime = sf::seconds(0);
        // NOTE: Always use brackets in for or if statements block
        else remainingTime -= elapsed;
        timerActive = false;
    }
}

void GameBoard::setTimerEnabled(bool enabled) {
    // NOTE: Always use brackets in for or if statements block
    if (!timerConfigured) return;
    if (enabled) {
        if (!timerActive && remainingTime > sf::seconds(0)) {
            timer.restart();
            timerActive = true;
        }
    }
    else {
        if (timerActive) {
            sf::Time elapsed = timer.getElapsedTime();
            // NOTE: Always use brackets in for or if statements block
            if (elapsed >= remainingTime) remainingTime = sf::seconds(0);
            // NOTE: Always use brackets in for or if statements block
            else remainingTime -= elapsed;
            timerActive = false;
        }
    }
}

bool GameBoard::isTimerActive() const {
    return timerConfigured && timerActive;
}

bool GameBoard::isTimeUp() const {
    // NOTE: Always use brackets in for or if statements block
    if (!timerConfigured) return false;
    if (timerActive) {
        return timer.getElapsedTime() >= remainingTime;
    }
    else {// NOTE: innecesary else
        return remainingTime <= sf::seconds(0);
    }
}

sf::Time GameBoard::getElapsedTime() {
    // NOTE: Complete this code it is important deal with errors
    if (!timerConfigured) return sf::seconds(0);
    if (!timerActive) {
        return remainingTime < sf::seconds(0) ? sf::seconds(0) : remainingTime;
    }
    sf::Time elapsed = timer.getElapsedTime();
    // NOTE: Complete this code it is important deal with errors
    if (elapsed >= remainingTime) return sf::seconds(0);
    return remainingTime - elapsed;
}

void GameBoard::drawTime(sf::RenderWindow& window) {
    sf::Time remaining = getElapsedTime();
    // NOTE: Complete this code it is important deal with errors
    if (remaining <= sf::seconds(0)) return;

    int totalSeconds = static_cast<int>(remaining.asSeconds());
    int minutes = totalSeconds / 60;
    int seconds = totalSeconds % 60;
    std::string timeStr = "Time: " + std::to_string(minutes) + ":" + (seconds < 10 ? "0" : "") + std::to_string(seconds);

    int width = window.getSize().x;
    int height = window.getSize().y;
    timeText.setString(timeStr);
    timeText.setPosition(sf::Vector2f((width / 8) * 7 - timeText.getGlobalBounds().width / 2,
        (height / (MAX_NUMBER_OF_ITEMS + 1) * 4) - width / 8));
    window.draw(timeText);
}

void GameBoard::addTime(float seconds) {
    // NOTE: Complete this code it is important deal with errors
    if (!timerConfigured) return;
    remainingTime += sf::seconds(seconds);
    // NOTE: Complete this code it is important deal with errors
    if (remainingTime < sf::seconds(0)) remainingTime = sf::seconds(0);
}

void GameBoard::setScoreToAchieve(int score) {
    scoreToAchieve = score;
}

void GameBoard::setMovesLimit(int moves) {
    movesLimit = moves;
}

int GameBoard::getCells(int x, int y) {
    return cells[x][y];
}

bool GameBoard::getMatches(int x, int y) {
    return matches[x][y];
}

void GameBoard::setMatch(int x, int y, bool val) {
    matches[x][y] = val;
}

bool GameBoard::formsMatchAt(int r, int c) const {
    int v = cells[r][c];
    // NOTE: Complete this code it is important deal with errors
    if (v < 0) return false;

    int count = 1;
    // NOTE: Always use one instruction for each line
    int j = c - 1; while (j >= 0 && cells[r][j] == v) { ++count; --j; }
    // NOTE: Always use one instruction for each line
    j = c + 1; while (j < 8 && cells[r][j] == v) { ++count; ++j; }
    // NOTE: Always use brackets in for or if statements block
    if (count >= 3) return true;

    count = 1;
    // NOTE: Always use one instruction for each line
    int i = r - 1; while (i >= 0 && cells[i][c] == v) { ++count; --i; }
    // NOTE: Always use one instruction for each line
    i = r + 1; while (i < 8 && cells[i][c] == v) { ++count; ++i; }
    return count >= 3;
}
    // NOTE: Why you use  ++var instead var++, chatgpt recommendation?
    // NOTE: Code too nested
    // NOTE: No use do while in this course
void GameBoard::dampenCombos() {
    const int ICE_TYPE = 5;
    for (int pass = 0; pass < 2; ++pass) {
        bool changed = false;
        // NOTE: Always use brackets in for or if statements block
        for (int r = 0; r < 8; ++r)
        for (int c = 0; c < 8; ++c) {
                // NOTE: Always use brackets in for or if statements block
                if (!spawned[r][c]) continue;
                // NOTE: Always use brackets in for or if statements block
                if (!formsMatchAt(r, c)) continue;
                int tries = 0;
                int original = cells[r][c];
                // NOTE: No use do while in this course
                do {
                    int v = randTypeWeighted(ICE_TYPE);
                    if (v == original) { ++tries; continue; }
                    cells[r][c] = v;
                    ++tries;
                } while (tries < 12 && formsMatchAt(r, c));
                changed = true;
            }
            // NOTE: Always use brackets in for or if statements block
        if (!changed) break;
    }
}
