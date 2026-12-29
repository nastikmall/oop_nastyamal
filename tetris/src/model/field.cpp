#include "field.h"
#include "config.h"

Field::Field() : cells(config::FIELD_HEIGHT,
                       std::vector<bool>(config::FIELD_WIDTH, false)) {
}

bool Field::is_inside(int x, int y) const {
    if (x < 0 || x >= config::FIELD_WIDTH ||
        y < 0 || y >= config::FIELD_HEIGHT) {
        return false;
    }

    return true;
}

bool Field::is_occupied(int x, int y) const {
    if (!is_inside(x, y)) {
        return true;
    }
    return cells[y][x];
}

void Field::set_cell(int x, int y, bool value) {
    if (!is_inside(x, y)) {
        return;
    }
    cells[y][x] = value;
}

void Field::clear() {
    for (int i = 0; i < config::FIELD_HEIGHT; i++) {
        for (int j = 0; j < config::FIELD_WIDTH; j++) {
            cells[i][j] = false;
        }
    }
}

int Field::clear_full_lines() {
    int cleared_lines = 0;

    int i = config::FIELD_HEIGHT - 1;
    while (i >= 0) {
        int cells_in_line = 0;
        for (int j = 0; j < config::FIELD_WIDTH; j++) {
            if (cells[i][j]) {
                cells_in_line++;
            }
        }
        if (cells_in_line == config::FIELD_WIDTH) {
            for (int k = i; k > 0; k--) {
                cells[k] = cells[k - 1];
            }
            cells[0] = std::vector<bool>(config::FIELD_WIDTH, false);
            cleared_lines++;
        } else {
            i--;
        }
    }

    return cleared_lines;
}
