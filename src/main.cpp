
#include <iostream>

#include "Input.h"

int main() {
    std::cout << "============================\n";
    std::cout << "         PAC-MAN             \n";
    std::cout << "============================\n";

    std::cout << "Project initialized!\n";

    Input input;

    while (true) {
        Key key = input.getKey();

        if (key == Key::Exit) {
            break;
        }
        switch (key) {
            case Key::Up: std::cout << "w\n"; break;
            case Key::Down: std::cout << "s\n"; break;
            case Key::Left: std::cout << "a\n"; break;
            case Key::Right: std::cout << "d\n"; break;
            case Key::Pause: std::cout << "p\n";break;
            case Key::Restart: std::cout << "r\n";break;
            default:break;
        }
    }
    return 0;
}
