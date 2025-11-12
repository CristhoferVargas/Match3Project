#pragma once
#include <array>
#include <string>

class SavesControlers {
public:
    SavesControlers() = default;

    void load();
    void save();
    void updateHighscores(int level, int score);
    std::array<int, 3> getTop3(int level) const;

private:
    std::array<std::array<int, 3>, 5> tops{}; // niveles 1..4 usan índices [1..4]
    std::string savePath = "saves/highscores.txt";
};
