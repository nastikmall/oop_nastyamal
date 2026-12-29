#ifndef TETRIS_VIEW_H
#define TETRIS_VIEW_H

#include "model/game.h"
#include "state/state_machine.h"

class View {
public:
    void draw(const Game &game, GameState state);
};

#endif //TETRIS_VIEW_H
