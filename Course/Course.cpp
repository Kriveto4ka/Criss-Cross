#include "criss_cross.h"
#include <iostream>
#include <string>

int main(int argc, char* argv[]) {
    if (argc < 3) {
        std::cerr << "Usage: crisscross <input1.txt> ... <output1.txt>  ...\n";
        return 1;
    }

    int numFiles = (argc - 1) / 2;
    for (int i = 0; i < numFiles; ++i) {
        std::string inputFile = argv[1 + i];
        std::string outputFile = argv[1 + numFiles + i];

        try {
            Crossword crossword;
            crossword.loadWords(inputFile);
            crossword.generate();
            crossword.saveGrid(outputFile);
        }
        catch (const std::exception& e) {
            std::cerr << "Error processing file " << inputFile << ": " << e.what() << '\n';
        }
    }

    return 0;
}