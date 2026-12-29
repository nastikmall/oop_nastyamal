#ifndef TETRIS_FIELD_H
#define TETRIS_FIELD_H

#include <vector>

class Field {
public:
    Field();

    bool is_inside(int x, int y) const;

    bool is_occupied(int x, int y) const;

    void set_cell(int x, int y, bool value);

    void clear();

    int clear_full_lines();

private:
    std::vector<std::vector<bool> > cells;
};

#endif //TETRIS_FIELD_H
