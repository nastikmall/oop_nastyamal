#ifndef LAB0_OUTFILE_WRITER_H
#define LAB0_OUTFILE_WRITER_H

#include <string>
#include <fstream>
#include <vector>

class OutFileWriter {
    std::string fileName;
    std::ofstream outFile;

public:
    OutFileWriter(const std::string &fileName);

    bool isOpen() const;

    void writeWords(const std::vector<std::pair<std::string, int> > &sortedWords, int totalWords);
};

#endif //LAB0_OUTFILE_WRITER_H
