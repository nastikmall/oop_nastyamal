#include "piece.h"

Piece::Piece(PieceType type) : type(type), x(3), y(0) {
    if (type == PieceType::I) {
        blocks = {{0, 0}, {1, 0}, {2, 0}, {3, 0}};
    } else if (type == PieceType::O) {
        blocks = {{0, 0}, {1, 0}, {0, 1}, {1, 1}};
    } else if (type == PieceType::T) {
        blocks = {{1, 0}, {0, 1}, {1, 1}, {2, 1}};
    } else if (type == PieceType::S) {
        blocks = {{1, 0}, {2, 0}, {0, 1}, {1, 1}};
    } else if (type == PieceType::Z) {
        blocks = {{0, 0}, {1, 0}, {1, 1}, {2, 1}};
    } else if (type == PieceType::J) {
        blocks = {{0, 0}, {0, 1}, {1, 1}, {2, 1}};
    } else if (type == PieceType::L) {
        blocks = {{2, 0}, {0, 1}, {1, 1}, {2, 1}};
    }
}

PieceType Piece::getType() const {
    return type;
}

void Piece::move_left() {
    x--;
}

void Piece::move_right() {
    x++;
}

void Piece::move_down() {
    y++;
}

void Piece::rotate() {
    if (type == PieceType::O) {
        return;
    }

    for (auto &block: blocks) {
        int new_x = -block.second;
        int new_y = block.first;
        block.first = new_x;
        block.second = new_y;
    }

    int min_x = blocks[0].first, min_y = blocks[0].second;
    for (auto &block: blocks) {
        if (block.first < min_x) {
            min_x = block.first;
        }
        if (block.second < min_y) {
            min_y = block.second;
        }
    }

    for (auto &block: blocks) {
        block.first -= min_x;
        block.second -= min_y;
    }
}

int Piece::get_x() const {
    return x;
}

int Piece::get_y() const {
    return y;
}

const std::vector<std::pair<int, int> > &Piece::get_blocks() const {
    return blocks;
}

int Piece::get_bonus_score() const {
    return 0;
}

std::unique_ptr<Piece> Piece::clone() const {
    return std::make_unique<Piece>(*this);
}

char Piece::get_symbol() const {
    return '#';
}