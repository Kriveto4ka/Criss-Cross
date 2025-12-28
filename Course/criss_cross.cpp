#include "criss_cross.h"
#include <fstream>
#include <algorithm>
#include <stdexcept>
#include <cctype>
#include <cmath>
#include <queue>
#include <tuple>

Crossword::Crossword() : SIZE(0) {}

void Crossword::loadWords(const std::string& filename) {
    std::ifstream in(filename);
    if (!in) throw std::runtime_error("Cannot open input file");

    words.clear();
    std::string w;
    while (in >> w) words.push_back(w);

    if (words.empty())
        throw std::runtime_error("No words in input");

    std::sort(words.begin(), words.end(),
        [](const std::string& a, const std::string& b) {
            return a.size() > b.size();
        });

    int maxLen = words[0].size();
    int totalLen = 0;
    for (const auto& word : words)
        totalLen += word.size();

    SIZE = std::max(maxLen + 2, (int)std::sqrt(totalLen * 4));

    grid.assign(SIZE, std::string(SIZE, ' '));
    cover.assign(SIZE, std::vector<int>(SIZE, 0));
    placedWords.clear();
}

bool Crossword::canPlace(const std::string& w, int r, int c, bool h) const {
    int dr = h ? 0 : 1;
    int dc = h ? 1 : 0;
    bool hasIntersection = false;

    for (size_t i = 0; i < w.size(); ++i) {
        int rr = r + dr * i;
        int cc = c + dc * i;
        if (rr < 0 || rr >= SIZE || cc < 0 || cc >= SIZE)
            return false;

        char ch = grid[rr][cc];

        if (ch == ' ') {
            if ((h && ((rr > 0 && grid[rr - 1][cc] != ' ') || (rr < SIZE - 1 && grid[rr + 1][cc] != ' '))) ||
                (!h && ((cc > 0 && grid[rr][cc - 1] != ' ') || (cc < SIZE - 1 && grid[rr][cc + 1] != ' ')))) {
                return false;
            }
        }
        else if (ch == w[i]) {
            hasIntersection = true;
        }
        else {
            return false;
        }
    }

    int rr_before = r - dr;
    int cc_before = c - dc;
    int rr_after = r + dr * static_cast<int>(w.size());
    int cc_after = c + dc * static_cast<int>(w.size());

    if (rr_before >= 0 && cc_before >= 0 && rr_before < SIZE && cc_before < SIZE) {
        if (grid[rr_before][cc_before] != ' ') return false;
    }
    if (rr_after >= 0 && cc_after >= 0 && rr_after < SIZE && cc_after < SIZE) {
        if (grid[rr_after][cc_after] != ' ') return false;
    }

    if (!hasIntersection && !placedWords.empty())
        return false;

    return true;
}

void Crossword::placeWord(const std::string& w, int r, int c, bool h) {
    int dr = h ? 0 : 1;
    int dc = h ? 1 : 0;
    for (size_t i = 0; i < w.size(); ++i) {
        int rr = r + dr * i;
        int cc = c + dc * i;
        grid[rr][cc] = w[i];
        cover[rr][cc]++;
    }
    placedWords.push_back({ w, r, c, h });
}

void Crossword::removeWord(const std::string& w, int r, int c, bool h) {
    int dr = h ? 0 : 1;
    int dc = h ? 1 : 0;
    for (size_t i = 0; i < w.size(); ++i) {
        int rr = r + dr * i;
        int cc = c + dc * i;
        cover[rr][cc]--;
        if (cover[rr][cc] == 0)
            grid[rr][cc] = ' ';
    }
    placedWords.pop_back();
}

int Crossword::countOverlap(const std::string& w, int r, int c, bool h) const {
    int overlap = 0;
    int dr = h ? 0 : 1;
    int dc = h ? 1 : 0;
    for (size_t i = 0; i < w.size(); ++i) {
        int rr = r + dr * i;
        int cc = c + dc * i;
        if (grid[rr][cc] == w[i])
            overlap++;
    }
    return overlap;
}

bool Crossword::backtrack(size_t index) {
    if (index == words.size()) {
        return true;
    }

    const std::string& w = words[index];
    if (placedWords.empty()) {
        int r = SIZE / 2;
        int c = (SIZE - static_cast<int>(w.size())) / 2;
        if (c < 0) c = 0;
        if (canPlace(w, r, c, true)) {
            placeWord(w, r, c, true);
            if (backtrack(index + 1)) return true;
            removeWord(w, r, c, true);
        }
        c = SIZE / 2;
        r = (SIZE - static_cast<int>(w.size())) / 2;
        if (r < 0) r = 0;
        if (canPlace(w, r, c, false)) {
            placeWord(w, r, c, false);
            if (backtrack(index + 1)) return true;
            removeWord(w, r, c, false);
        }
        return false;
    }

    std::vector<std::tuple<int, int, bool, int>> positions;
    for (int r = 0; r < SIZE; ++r) {
        for (int c = 0; c < SIZE; ++c) {
            for (bool horizontal : {true, false}) {
                if (canPlace(w, r, c, horizontal)) {
                    int overlap = countOverlap(w, r, c, horizontal);
                    positions.emplace_back(r, c, horizontal, overlap);
                }
            }
        }
    }

    std::sort(positions.begin(), positions.end(),
        [](const auto& a, const auto& b) {
            return std::get<3>(a) > std::get<3>(b);
        });

    for (const auto& pos : positions) {
        int r = std::get<0>(pos);
        int c = std::get<1>(pos);
        bool horizontal = std::get<2>(pos);
        placeWord(w, r, c, horizontal);
        if (backtrack(index + 1)) {
            return true;
        }
        removeWord(w, r, c, horizontal);
    }

    return false;
}

void Crossword::trimGrid() {
    int min_row = SIZE, max_row = -1;
    int min_col = SIZE, max_col = -1;

    for (int i = 0; i < SIZE; ++i) {
        for (int j = 0; j < SIZE; ++j) {
            if (grid[i][j] != ' ') {
                min_row = std::min(min_row, i);
                max_row = std::max(max_row, i);
                min_col = std::min(min_col, j);
                max_col = std::max(max_col, j);
            }
        }
    }

    if (max_row == -1) {
        grid = { " " };
        return;
    }

    int new_rows = max_row - min_row + 1;
    int new_cols = max_col - min_col + 1;
    std::vector<std::string> new_grid(new_rows, std::string(new_cols, ' '));

    for (int i = 0; i < new_rows; ++i) {
        for (int j = 0; j < new_cols; ++j) {
            new_grid[i][j] = grid[min_row + i][min_col + j];
        }
    }

    grid = new_grid;
}

void Crossword::generate() {
    if (words.empty()) return;
    if (!backtrack(0)) {
        throw std::runtime_error("Cannot place all words");
    }
    trimGrid();
}

void Crossword::saveGrid(const std::string& filename) const {
    std::ofstream out(filename);
    if (!out) throw std::runtime_error("Cannot open output file");
    for (const auto& row : grid) {
        out << row << '\n';
    }
}