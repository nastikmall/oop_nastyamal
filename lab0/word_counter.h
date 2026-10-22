#ifndef LAB0_WORD_COUNTER_H
#define LAB0_WORD_COUNTER_H

#include <string>
#include <map>

class WordCounter {
    std::map<std::string, int> wordCounts;
    int totalWords = 0;
    std::string currWord;

    void buildWord(unsigned char c);

public:
    void addLine(const std::string &line);

    void finalizeWord();

    std::map<std::string, int> getWordCounts() const;

    int getTotalWords() const;
};

#endif
