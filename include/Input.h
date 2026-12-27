#pragma once

#include <termios.h>
#include "Key.h"

class Input {
public:
    Input();
    ~Input();

    Input(const Input&) = delete;
    Input& operator=(const Input&) = delete;

    Key getKey();

private:
    termios originalSettings_{};

    void enableRawMode();
    void disableRawMode();
    bool hasInput(int timeoutMs);
};