#ifndef TETRIS_CONTROLLER_H
#define TETRIS_CONTROLLER_H

#include "input/input.h"
#include "mode/game_mode.h"
#include "state/state_machine.h"
#include "model/game.h"
#include "view/view.h"

#include <memory>

class Controller {
public:
    void run();

private:
    Input input;

    std::unique_ptr<GameMode> game_mode;

    StateMachine state_machine;
    Game game;
    View view;

    void choose_mode();
};

#endif //TETRIS_CONTROLLER_H
