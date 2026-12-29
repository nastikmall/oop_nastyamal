#ifndef TETRIS_PIECE_H
#define TETRIS_PIECE_H

#include <vector>
#include <utility>

enum class PieceType {
    I, O, T, S, Z, J, L
};

class Piece {
public:
    Piece(PieceType type);

    PieceType getType() const;

    void move_left();

    void move_right();

    void move_down();

    void rotate();

    int get_x() const;

    int get_y() const;

    const std::vector<std::pair<int, int> > &get_blocks() const;

private:
    PieceType type;
    int x, y;
    std::vector<std::pair<int, int> > blocks;
};

#endif //TETRIS_PIECE_H
