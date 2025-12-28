#ifndef CRISS_CROSS_H
#define CRISS_CROSS_H

#include <vector>
#include <string>

struct Word {
    std::string text;
    int row;
    int col;
    bool horizontal;
};

class Crossword {
public:
    Crossword();
    void loadWords(const std::string& filename);
    void generate();
    void saveGrid(const std::string& filename) const;

private:
    int SIZE;
    std::vector<std::string> grid;
    std::vector<Word> placedWords;
    std::vector<std::string> words;
    std::vector<std::vector<int>> cover;

    bool canPlace(const std::string& w, int r, int c, bool h) const;
    void placeWord(const std::string& w, int r, int c, bool h);
    void removeWord(const std::string& w, int r, int c, bool h);
    int countOverlap(const std::string& w, int r, int c, bool h) const;
    bool backtrack(size_t index);
    void trimGrid();
};

#endif