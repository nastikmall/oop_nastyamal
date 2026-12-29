#ifndef TETRIS_CONTROLLER_H
#define TETRIS_CONTROLLER_H

#include "input/input.h"
#include "state/state_machine.h"
#include "model/game.h"
#include "view/view.h"

class Controller {
public:
    void run();

private:
    Input input;

    StateMachine state_machine;
    Game game;
    View view;
};

#endif //TETRIS_CONTROLLER_H
