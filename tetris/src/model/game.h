#ifndef TETRIS_GAME_H
#define TETRIS_GAME_H

#include <memory>

#include "mode/game_mode.h"
#include "field.h"
#include "piece.h"

class Game {
public:
    Game();

    void move_left();

    void move_right();

    void move_down(const GameMode &game_mode);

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

    std::unique_ptr<Piece> current_piece;

    int score;

    bool is_valid_position(const Piece &piece) const;

    void update_score(const GameMode &game_mode);
};

#endif //TETRIS_GAME_H
