#include "state_machine.h"

#include <map>
#include <utility>

StateMachine::StateMachine() : cur_state(GameState::START) {
}

GameState StateMachine::get_cur_state() const {
    return cur_state;
}

bool StateMachine::handle_event(GameEvent event) {
    static const std::map<std::pair<GameState, GameEvent>, GameState> state_map = {
        {{GameState::START, GameEvent::START_GAME}, GameState::PLAYING},
        {{GameState::PLAYING, GameEvent::GAME_OVER}, GameState::GAME_OVER},
        {{GameState::GAME_OVER, GameEvent::RESTART}, GameState::PLAYING},
        {{GameState::START, GameEvent::QUIT_GAME}, GameState::EXIT},
        {{GameState::PLAYING, GameEvent::QUIT_GAME}, GameState::EXIT},
        {{GameState::GAME_OVER, GameEvent::QUIT_GAME}, GameState::EXIT},
        {{GameState::PLAYING, GameEvent::PAUSE}, GameState::PAUSED},
        {{GameState::PAUSED, GameEvent::PAUSE}, GameState::PLAYING},
        {{GameState::PAUSED, GameEvent::QUIT_GAME}, GameState::EXIT}
    };

    const auto transition = state_map.find({cur_state, event});

    if (transition == state_map.end()) {
        return false;
    }

    cur_state = transition->second;
    return true;
}
