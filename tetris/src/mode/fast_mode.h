#ifndef TETRIS_FAST_MODE_H
#define TETRIS_FAST_MODE_H
#include "game_mode.h"

class FastMode : public GameMode {
public:
    int get_drop_interval() const override;

    int get_line_score(int lines) const override;
};

#endif //TETRIS_FAST_MODE_H
