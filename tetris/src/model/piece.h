#ifndef TETRIS_PIECE_H
#define TETRIS_PIECE_H

#include <memory>
#include <vector>
#include <utility>

enum class PieceType {
    I, O, T, S, Z, J, L
};

class Piece {
public:
    Piece(PieceType type);

    virtual ~Piece() = default;

    PieceType getType() const;

    void move_left();

    void move_right();

    virtual void move_down();

    void rotate();

    int get_x() const;

    int get_y() const;

    const std::vector<std::pair<int, int> > &get_blocks() const;

    virtual int get_bonus_score() const;

    virtual std::unique_ptr<Piece> clone() const;

    virtual char get_symbol() const;

private:
    PieceType type;
    int x, y;
    std::vector<std::pair<int, int> > blocks;
};

#endif //TETRIS_PIECE_H
