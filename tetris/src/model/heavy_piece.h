#ifndef TETRIS_HEAVY_PIECE_H
#define TETRIS_HEAVY_PIECE_H

#include "piece.h"

class HeavyPiece : public Piece {
public:
    HeavyPiece(PieceType type);

    void move_down() override;

    std::unique_ptr<Piece> clone() const override;

    char get_symbol() const override;
};

#endif //TETRIS_HEAVY_PIECE_H
