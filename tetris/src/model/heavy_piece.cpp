#include "heavy_piece.h"

HeavyPiece::HeavyPiece(PieceType type) : Piece(type) {
}

void HeavyPiece::move_down() {
    Piece::move_down();
    Piece::move_down();
}

std::unique_ptr<Piece> HeavyPiece::clone() const {
    return std::make_unique<HeavyPiece>(*this);
}

char HeavyPiece::get_symbol() const {
    return 'H';
}
