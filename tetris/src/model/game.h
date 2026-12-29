#ifndef TETRIS_GAME_H
#define TETRIS_GAME_H

#include "field.h"
#include "piece.h"

class Game {
public:
    Game();

    void move_left();

    void move_right();

    void move_down();

    void lock_piece();

    void spawn_piece();

    bool is_game_over() const;

    void reset();

    void rotate_piece();

    const Field &get_field() const;

    const Piece &get_current_piece() const;

    int get_score() const;

private:
    Field field;
    Piece current_piece;

    int score;

    bool is_valid_position(const Piece &piece) const;

    void update_score();
};

#endif //TETRIS_GAME_H
