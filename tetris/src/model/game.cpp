#include "game.h"

#include <random>

Game::Game() : field(), current_piece(PieceType::T), score(0) {
}

bool Game::is_valid_position(const Piece &piece) const {
    const auto &blocks = piece.get_blocks();

    for (const auto &block: blocks) {
        int x = piece.get_x() + block.first;
        int y = piece.get_y() + block.second;
        if (field.is_occupied(x, y)) {
            return false;
        }
    }

    return true;
}

void Game::move_left() {
    Piece test_piece = current_piece;
    test_piece.move_left();
    if (!is_valid_position(test_piece)) {
        return;
    }
    current_piece = test_piece;
}

void Game::move_right() {
    Piece test_piece = current_piece;
    test_piece.move_right();
    if (!is_valid_position(test_piece)) {
        return;
    }
    current_piece = test_piece;
}

void Game::move_down() {
    Piece test_piece = current_piece;
    test_piece.move_down();
    if (is_valid_position(test_piece)) {
        current_piece = test_piece;
        return;
    }

    lock_piece();
    update_score();
    spawn_piece();
}

void Game::lock_piece() {
    for (const auto &block: current_piece.get_blocks()) {
        int x = current_piece.get_x() + block.first;
        int y = current_piece.get_y() + block.second;
        field.set_cell(x, y, true);
    }
}

void Game::update_score() {
    score += field.clear_full_lines();
}

void Game::spawn_piece() {
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<> distrib(0, 6);

    int random_type = distrib(gen);
    if (random_type == 0) {
        current_piece = Piece(PieceType::I);
    } else if (random_type == 1) {
        current_piece = Piece(PieceType::O);
    } else if (random_type == 2) {
        current_piece = Piece(PieceType::T);
    } else if (random_type == 3) {
        current_piece = Piece(PieceType::S);
    } else if (random_type == 4) {
        current_piece = Piece(PieceType::Z);
    } else if (random_type == 5) {
        current_piece = Piece(PieceType::J);
    } else if (random_type == 6) {
        current_piece = Piece(PieceType::L);
    }
}

bool Game::is_game_over() const {
    if (!is_valid_position(current_piece)) {
        return true;
    }
    return false;
}

void Game::rotate_piece() {
    Piece test_piece = current_piece;
    test_piece.rotate();
    if (!is_valid_position(test_piece)) {
        return;
    }
    current_piece = test_piece;
}

const Field &Game::get_field() const {
    return field;
}

const Piece &Game::get_current_piece() const {
    return current_piece;
}

int Game::get_score() const {
    return score;
}

void Game::reset() {
    field.clear();
    spawn_piece();
    score = 0;
}
