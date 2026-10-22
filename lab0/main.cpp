#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <algorithm>

#include "word_counter.h"
#include "comparator.h"
#include "outfile_writer.h"
#include "infile_reader.h"

const int ARGS_COUNT = 3;
const int INDEX_INFILE = 1;
const int INDEX_OUTFILE = 2;

int main(int argc, char *argv[]) {
    if (argc != ARGS_COUNT) {
        std::cerr << "Usage: file.exe <input file> <output file>" << std::endl;
        return 1;
    }

    InFileReader reader(argv[INDEX_INFILE]);
    if (!reader.isOpen()) {
        return 1;
    }

    WordCounter wordCounter;
    std::string line;
    while (reader.readLine(line)) {
        wordCounter.addLine(line);
    }
    wordCounter.finalizeWord();

    auto wordCounts = wordCounter.getWordCounts();
    int totalWords = wordCounter.getTotalWords();

    std::vector<std::pair<std::string, int> > sortedWords(wordCounts.begin(), wordCounts.end());
    std::sort(sortedWords.begin(), sortedWords.end(), WordComparator());

    OutFileWriter writer(argv[INDEX_OUTFILE]);
    if (!writer.isOpen()) {
        return 1;
    }
    writer.writeWords(sortedWords, totalWords);

    return 0;
}
