#include "fast_mode.h"

int FastMode::get_drop_interval() const {
    return 500;
}

int FastMode::get_line_score(int lines) const {
    if (lines <= 0) {
        return 0;
    }
    return 200 * lines * lines;
}
