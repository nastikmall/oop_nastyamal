#include "bonus_piece.h"

BonusPiece::BonusPiece(PieceType type) : Piece(type) {
}

int BonusPiece::get_bonus_score() const {
    return 500;
}

std::unique_ptr<Piece> BonusPiece::clone() const {
    return std::make_unique<BonusPiece>(*this);
}

char BonusPiece::get_symbol() const {
    return 'O';
}