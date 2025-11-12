#include "SavesControlers.h"
#include <filesystem>
#include <fstream>
#include <algorithm>

using namespace std;

void SavesControlers::load()
{
    namespace fs = std::filesystem;
    if (!fs::exists(fs::path(savePath).parent_path())) {
        fs::create_directories(fs::path(savePath).parent_path());
    }
    ifstream in(savePath);
    if (!in) return;
    for (int lvl = 1; lvl <= 4; ++lvl) {
        for (int i = 0; i < 3; ++i) {
            int v; if (!(in >> v)) v = 0;
            tops[lvl][i] = v;
        }
    }
}

void SavesControlers::save()
{
    namespace fs = std::filesystem;
    if (!fs::exists(fs::path(savePath).parent_path())) {
        fs::create_directories(fs::path(savePath).parent_path());
    }
    ofstream out(savePath, ios::trunc);
    if (!out) return;
    for (int lvl = 1; lvl <= 4; ++lvl) {
        for (int i = 0; i < 3; ++i) out << tops[lvl][i] << (i == 2 ? '\n' : ' ');
    }
}

void SavesControlers::updateHighscores(int level, int score)
{
    if (level < 1 || level > 4) return;
    auto& arr = tops[level];
    arr[2] = std::max(arr[2], score);
    std::sort(arr.begin(), arr.end(), std::greater<int>());
}

std::array<int, 3> SavesControlers::getTop3(int level) const
{
    if (level < 1 || level > 4) return { 0,0,0 };
    return tops[level];
}
