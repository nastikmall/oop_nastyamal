#ifndef TETRIS_GAME_MODE_H
#define TETRIS_GAME_MODE_H

class GameMode {
public:
    virtual ~GameMode() = default;

    virtual int get_drop_interval() const = 0;

    virtual int get_line_score(int lines) const = 0;
};

#endif //TETRIS_GAME_MODE_H
