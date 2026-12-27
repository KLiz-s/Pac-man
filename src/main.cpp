
#include <iostream>

#include "Input.h"
#include "Renderer.h"

int main() {
    std::cout << "============================\n";
    std::cout << "         PAC-MAN             \n";
    std::cout << "============================\n";

    Input input;
    Renderer renderer;
    Board board;
    std::string errorMessage;
    board.loadFromFile("resources/maps/level1.txt", errorMessage);
    Player player(board.getPlayerSpawn());
    renderer.clearScreen();
    renderer.renderBoard(board, player);
    int currentRowOffset = 0;
    int currentColOffset = 1;
    while (true) {
        Key key = input.getKey();

        if (key == Key::Exit) {
            break;
        }
        switch (key) {
            case Key::Up: {
                currentRowOffset = -1;
                currentColOffset = 0;
        player.move(currentRowOffset, currentColOffset, board);
                break;
            }
            case Key::Down: {
                currentRowOffset = 1;
                currentColOffset = 0;
        player.move(currentRowOffset, currentColOffset, board);
                break;
            }
            case Key::Left: {
                currentRowOffset = 0;
                currentColOffset = -1;
        player.move(currentRowOffset, currentColOffset, board);
                break;
            }
            case Key::Right: {
                currentRowOffset = 0;
                currentColOffset = 1;
        player.move(currentRowOffset, currentColOffset, board);
                break;
            }
            case Key::Pause: std::cout << "p\n";break;
            case Key::Restart: std::cout << "r\n";break;
            default:break;
        }

        renderer.clearScreen();
        renderer.renderBoard(board, player);
    }
    return 0;
}
