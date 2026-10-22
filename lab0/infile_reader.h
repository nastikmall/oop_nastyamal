#ifndef LAB0_INFILE_READER_H
#define LAB0_INFILE_READER_H

#include <fstream>
#include <string>

class InFileReader {
    std::string fileName;
    std::ifstream inFile;

public:
    InFileReader(const std::string &fileName);

    bool isOpen() const;

    bool readLine(std::string &line);
};

#endif //LAB0_INFILE_READER_H
