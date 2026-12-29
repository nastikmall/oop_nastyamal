#include "classic_mode.h"

int ClassicMode::get_drop_interval() const {
    return 1000;
}

int ClassicMode::get_line_score(int lines) const {
    if (lines <= 0) {
        return 0;
    }
    return 100 * lines * lines;
}
