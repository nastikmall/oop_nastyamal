#include "outfile_writer.h"

#include <iomanip>
#include <iostream>

OutFileWriter::OutFileWriter(const std::string &fileName) {
    outFile.open(fileName);
    if (!outFile.is_open()) {
        std::cerr << "Error opening file " << fileName << std::endl;
        return;
    }
}

bool OutFileWriter::isOpen() const {
    return outFile.is_open();
}

void OutFileWriter::writeWords(const std::vector<std::pair<std::string, int> > &sortedWords, int totalWords) {
    for (const auto &item: sortedWords) {
        double percent = 0.0;
        if (totalWords > 0) {
            percent = (item.second * 100.0) / totalWords;
        }
        outFile << item.first << ";" << item.second << ";"
                << std::fixed << std::setprecision(2) << percent << "%" << std::endl;
    }
}
