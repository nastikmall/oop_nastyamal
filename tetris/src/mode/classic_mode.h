#ifndef TETRIS_CLASSIC_MODE_H
#define TETRIS_CLASSIC_MODE_H
#include "game_mode.h"

class ClassicMode : public GameMode {
public:
    int get_drop_interval() const override;

    int get_line_score(int lines) const override;
};

#endif //TETRIS_CLASSIC_MODE_H
