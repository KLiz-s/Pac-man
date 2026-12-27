#include "Input.h"
#include <unistd.h>
#include <stdexcept>
#include <iostream>
#include <cctype>
#include <cerrno>
#include <poll.h>

Input::Input() {
    if (tcgetattr(STDIN_FILENO, &originalSettings_) == -1) {
        throw std::runtime_error("Failed to get terminal attributes");
    }
    enableRawMode();
}

Input::~Input() {
    disableRawMode();
}

void Input::enableRawMode() {
    termios newSettings = originalSettings_;
    newSettings.c_lflag &= ~(ICANON);
    newSettings.c_lflag &= ~(ECHO);
    newSettings.c_cc[VMIN] = 0;
    newSettings.c_cc[VTIME] = 0;
    if (tcsetattr(STDIN_FILENO, TCSANOW, &newSettings) == -1) {
        throw std::runtime_error("Failed to set terminal attributes");
    }
}

void Input::disableRawMode() {
    if (tcsetattr(STDIN_FILENO, TCSANOW, &originalSettings_) == -1) {
        std::cerr << "Warning: failed to restore terminal attributes\n";
    }
}

Key Input::getKey() {
    char input;
    ssize_t bytesRead = read(STDIN_FILENO, &input, 1);

    if (bytesRead == -1) {
        if (errno == EINTR) {
            return Key::None;
        }

        throw std::runtime_error("Failed to read from stdin");
    }
    if (bytesRead == 0) {
        return Key::None;
    }

    char key = static_cast<char>(
        std::tolower(static_cast<unsigned char>(input))
    );

    switch (key) {
        case 'w': return Key::Up;
        case 's': return Key::Down;
        case 'a': return Key::Left;
        case 'd': return Key::Right;
        case 'p': return Key::Pause;
        case 'r': return Key::Restart;
        case 'q': return Key::Exit;
        case 27: // Escape key
        {
            if (!hasInput(30)) {
                return Key::Exit;
            }

            char secondByte;

            if (read(STDIN_FILENO, &secondByte, 1) != 1) {
                return Key::None;
            }

            if (secondByte != '[') {
                return Key::None;
            }

            if (!hasInput(30)) {
                return Key::None;
            }

            char thirdByte;

            if (read(STDIN_FILENO, &thirdByte, 1) != 1) {
                return Key::None;
            }

            switch (thirdByte) {
                case 'A': return Key::Up;
                case 'B': return Key::Down;
                case 'C': return Key::Right;
                case 'D': return Key::Left;
                default: return Key::None;
            }
        }
        default: return Key::None;
    }
}

bool Input::hasInput(int timeoutMs) {
    pollfd descriptor{};

    descriptor.fd = STDIN_FILENO;
    descriptor.events = POLLIN;

    int result = poll(&descriptor, 1, timeoutMs);

    if (result == 0) {
        return false;
    }

    if (result == -1) {
        if (errno == EINTR) {
            return false;
        }

        throw std::runtime_error("Failed to poll stdin");
    }

    return (descriptor.revents & POLLIN) != 0;
}
