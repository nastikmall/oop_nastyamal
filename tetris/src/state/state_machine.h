#ifndef TETRIS_STATE_MACHINE_H
#define TETRIS_STATE_MACHINE_H

enum class GameState {
    START,
    PLAYING,
    PAUSED,
    GAME_OVER,
    EXIT
};

enum class GameEvent {
    START_GAME,
    GAME_OVER,
    PAUSE,
    RESTART,
    QUIT_GAME
};

class StateMachine {
public:
    StateMachine();

    GameState get_cur_state() const;

    bool handle_event(GameEvent event);

private:
    GameState cur_state;
};

#endif //TETRIS_STATE_MACHINE_H
