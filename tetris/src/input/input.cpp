//эти файлы, чтобы работало все корректно
//на разных операционных системах

#include "input.h"

#ifdef _WIN32
    #include <conio.h>
#else
    #include <termios.h>
    #include <unistd.h>
    #include <sys/select.h>
#endif

#ifndef _WIN32
    static termios old_terminal;
#endif

void Input::init() { //сохраняет настройки терминала и отключает ожидание enter
    #ifndef _WIN32
        //сохраняем исходные настройки терминала
        if (tcgetattr(STDIN_FILENO, &old_terminal) == -1) {
            return;
        }

        //создаём новые настройки на основе исходных
        termios new_terminal = old_terminal;
        new_terminal.c_lflag &= ~(ICANON | ECHO);

        new_terminal.c_cc[VMIN] = 0;
        new_terminal.c_cc[VTIME] = 0;

        //применяем новые настройки
        if (tcsetattr(STDIN_FILENO, TCSANOW, &new_terminal) == -1) {
            return;
        }

        initialized = true;
    #endif
}

bool Input::key_pressed() { //проверяет, есть ли ввод
    #ifdef _WIN32
        return _kbhit();
    #else
        fd_set set;
        FD_ZERO(&set);
        FD_SET(STDIN_FILENO, &set);

        timeval timeout = {0, 0};

        return select(STDIN_FILENO + 1, &set, nullptr, nullptr, &timeout) > 0;
    #endif
}

char Input::read_key() {  //получает символ
    #ifdef _WIN32
        return _getch();
    #else
        char key = '\0';

        if (read(STDIN_FILENO, &key, 1) != 1) {
            return '\0';
        }

        return key;
    #endif
}

void Input::restore() { //возвращает исходные настройки
    #ifndef _WIN32
        if (initialized) {
            tcsetattr(STDIN_FILENO, TCSANOW, &old_terminal);
            initialized = false;
        }
    #endif
}
