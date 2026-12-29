#ifndef TETRIS_BONUS_PIECE_H
#define TETRIS_BONUS_PIECE_H

#include "piece.h"

class BonusPiece : public Piece {
public:
    BonusPiece(PieceType type);

    int get_bonus_score() const override;

    std::unique_ptr<Piece> clone() const override;

    char get_symbol() const override;
};

#endif //TETRIS_BONUS_PIECE_H
