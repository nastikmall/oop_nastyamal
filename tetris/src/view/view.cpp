#include "view.h"
#include "config.h"

#include <iostream>
//#include <windows.h>

void View::draw(const Game &game, GameState state) {
    /* HANDLE console = GetStdHandle(STD_OUTPUT_HANDLE);
    COORD cursor_position = {0, 0};

    SetConsoleCursorPosition(console, cursor_position); */

    // для перемещения курсора консоли в начало окна,
    // чтобы перерисовывать поле, не выводить ниже
    std::cout << "\033[H";

    const Field &field = game.get_field();
    const Piece &piece = game.get_current_piece();
    int score = game.get_score();

    int piece_x = piece.get_x();
    int piece_y = piece.get_y();
    const auto &blocks = piece.get_blocks();

    std::cout << '+';
    for (int j = 0; j < config::FIELD_WIDTH; j++) {
        std::cout << '-';
    }
    std::cout << "+\n";

    for (int i = 0; i < config::FIELD_HEIGHT; i++) {
        std::cout << '|';
        for (int j = 0; j < config::FIELD_WIDTH; j++) {
            bool occupied = field.is_occupied(j, i);

            for (const auto &block: blocks) {
                if (i == piece_y + block.second && j == piece_x + block.first) {
                    occupied = true;
                }
            }

            if (occupied) {
                std::cout << '#';
            } else {
                std::cout << ' ';
            }
        }
        std::cout << "|\n";
    }

    std::cout << '+';
    for (int j = 0; j < config::FIELD_WIDTH; j++) {
        std::cout << '-';
    }
    std::cout << "+\n";

    std::cout << "\nScore: " << score << '\n';

    std::string status(12, ' ');
    if (state == GameState::PAUSED) {
        std::cout << "PAUSED   \n";
    } else if (state == GameState::GAME_OVER) {
        std::cout << "GAME OVER\n";
    }

    std::cout << "\033[J";
}
