#ifndef TETRIS_INPUT_H
#define TETRIS_INPUT_H

class Input {
public:
    void init();

    bool key_pressed();

    char read_key();

    void restore();

private:
    bool initialized = false;
};

#endif //TETRIS_INPUT_H
