#include "game.h"
#include "bonus_piece.h"
#include "heavy_piece.h"

#include <random>

Game::Game() : field(), current_piece(std::make_unique<Piece>(PieceType::T)), score(0) {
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
    std::unique_ptr<Piece> test_piece = current_piece->clone();
    test_piece->move_left();
    if (!is_valid_position(*test_piece)) {
        return;
    }
    current_piece = std::move(test_piece);
}

void Game::move_right() {
    std::unique_ptr<Piece> test_piece = current_piece->clone();
    test_piece->move_right();
    if (!is_valid_position(*test_piece)) {
        return;
    }
    current_piece = std::move(test_piece);
}

void Game::move_down(const GameMode &game_mode) {
    std::unique_ptr<Piece> test_piece = current_piece->clone();
    test_piece->move_down();
    if (is_valid_position(*test_piece)) {
        current_piece = std::move(test_piece);
        return;
    }

    test_piece = current_piece->clone();
    test_piece->Piece::move_down();
    if (is_valid_position(*test_piece)) {
        current_piece = std::move(test_piece);
    }

    lock_piece();
    update_score(game_mode);
    spawn_piece();
}

void Game::lock_piece() {
    for (const auto &block: current_piece->get_blocks()) {
        int x = current_piece->get_x() + block.first;
        int y = current_piece->get_y() + block.second;
        field.set_cell(x, y, true);
    }

    score += current_piece->get_bonus_score();
}

void Game::update_score(const GameMode &game_mode) {
    int cleared_lines = field.clear_full_lines();
    score += game_mode.get_line_score(cleared_lines);
}

void Game::spawn_piece() {
    std::random_device rd;
    std::mt19937 gen(rd());

    std::uniform_int_distribution<> type_distrib(0, 6);
    std::uniform_int_distribution<> piece_distrib(1, 10);

    int random_type = type_distrib(gen);
    int random_piece = piece_distrib(gen);

    PieceType type;

    if (random_type == 0) {
        type = PieceType::I;
    } else if (random_type == 1) {
        type = PieceType::O;
    } else if (random_type == 2) {
        type = PieceType::T;
    } else if (random_type == 3) {
        type = PieceType::S;
    } else if (random_type == 4) {
        type = PieceType::Z;
    } else if (random_type == 5) {
        type = PieceType::J;
    } else {
        type = PieceType::L;
    }

    if (random_piece <= 2) {
        current_piece = std::make_unique<BonusPiece>(type);
    } else if (random_piece <= 4) {
        current_piece = std::make_unique<HeavyPiece>(type);
    } else {
        current_piece = std::make_unique<Piece>(type);
    }
}

bool Game::is_game_over() const {
    if (!is_valid_position(*current_piece)) {
        return true;
    }
    return false;
}

void Game::rotate_piece() {
    std::unique_ptr<Piece> test_piece = current_piece->clone();
    test_piece->rotate();
    if (!is_valid_position(*test_piece)) {
        return;
    }
    current_piece = std::move(test_piece);
}

const Field &Game::get_field() const {
    return field;
}

const Piece &Game::get_current_piece() const {
    return *current_piece;
}

int Game::get_score() const {
    return score;
}

void Game::reset() {
    field.clear();
    spawn_piece();
    score = 0;
}
