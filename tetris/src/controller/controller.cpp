#include "controller.h"
#include "mode/classic_mode.h"
#include "mode/fast_mode.h"

#include <iostream>
#include <chrono>
#include <thread>

void Controller::run() {
    input.init();

    choose_mode();
    std::cout << "\033[2J\033[H";

    state_machine.handle_event(GameEvent::START_GAME);

    view.draw(game, state_machine.get_cur_state());

    auto last_drop = std::chrono::steady_clock::now();

    bool need_redraw = false;

    while (state_machine.get_cur_state() != GameState::EXIT) {
        while (state_machine.get_cur_state() != GameState::GAME_OVER &&
               state_machine.get_cur_state() != GameState::EXIT) {
            if (input.key_pressed()) {
                char key = input.read_key();

                if (state_machine.get_cur_state() == GameState::PLAYING ||
                    key == 'p' || key == 'q') {
                    switch (key) {
                        case 'a':
                            game.move_left();
                            need_redraw = true;
                            break;
                        case 'd':
                            game.move_right();
                            need_redraw = true;
                            break;
                        case 's':
                            game.move_down(*game_mode);
                            need_redraw = true;
                            break;
                        case 'w':
                            game.rotate_piece();
                            need_redraw = true;
                            break;
                        case 'p': {
                            GameState stop_state = state_machine.get_cur_state();
                            state_machine.handle_event(GameEvent::PAUSE);
                            need_redraw = true;
                            if (stop_state == GameState::PAUSED) {
                                last_drop = std::chrono::steady_clock::now();
                            }
                            break;
                        }
                        case 'q':
                            state_machine.handle_event(GameEvent::QUIT_GAME);
                            break;
                        default:
                            break;
                    }
                }
            }

            if (state_machine.get_cur_state() == GameState::GAME_OVER ||
                state_machine.get_cur_state() == GameState::EXIT) {
                break;
            }

            auto current_time = std::chrono::steady_clock::now();
            if (state_machine.get_cur_state() == GameState::PLAYING &&
                current_time - last_drop > std::chrono::milliseconds(game_mode->get_drop_interval())) {
                game.move_down(*game_mode);
                need_redraw = true;
                last_drop = current_time;
            }

            if (state_machine.get_cur_state() == GameState::PLAYING && game.is_game_over()) {
                state_machine.handle_event(GameEvent::GAME_OVER);
            }

            if ((state_machine.get_cur_state() == GameState::PLAYING ||
                 state_machine.get_cur_state() == GameState::PAUSED) && need_redraw) {
                view.draw(game, state_machine.get_cur_state());
                need_redraw = false;
            }

            std::this_thread::sleep_for(std::chrono::milliseconds(10));
        }


        if (state_machine.get_cur_state() == GameState::GAME_OVER) {
            view.draw(game, state_machine.get_cur_state());

            std::cout << "\nPress R to restart or Q to quit: ";

            while (!input.key_pressed()) {
                std::this_thread::sleep_for(std::chrono::milliseconds(10));
            }
            char key = input.read_key();

            if (key == 'r' || key == 'R') {
                game.reset();
                state_machine.handle_event(GameEvent::RESTART);
                last_drop = std::chrono::steady_clock::now();
                need_redraw = true;
            } else if (key == 'q' || key == 'Q') {
                state_machine.handle_event(GameEvent::QUIT_GAME);
            }
        }
    }

    std::cout << "\nPress any key to exit...";

    while (!input.key_pressed()) {
        std::this_thread::sleep_for(std::chrono::milliseconds(10));
    }
    input.read_key();

    input.restore();
}

void Controller::choose_mode() {
    std::cout << "Choose mode: Classic (press C) or Fast (press F)\n";
    std::cout << "(P.S. # - regular piece, O - bonus piece, H - heavy piece)\n";

    while (true) {
        if (input.key_pressed()) {
            char key = input.read_key();

            if (key == 'c' || key == 'C') {
                game_mode = std::make_unique<ClassicMode>();
                return;
            }

            if (key == 'f' || key == 'F') {
                game_mode = std::make_unique<FastMode>();
                return;
            }
        }
        std::this_thread::sleep_for(std::chrono::milliseconds(10));
    }
}
