#include "infile_reader.h"

#include <iostream>

InFileReader::InFileReader(const std::string &fileName) {
    inFile.open(fileName);
    if (!inFile.is_open()) {
        std::cerr << "Error opening file " << fileName << std::endl;
        return;
    }
}

bool InFileReader::isOpen() const {
    return inFile.is_open();
}

bool InFileReader::readLine(std::string &line) {
    return static_cast<bool>(std::getline(inFile, line));
}
