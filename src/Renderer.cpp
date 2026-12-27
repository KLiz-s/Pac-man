#include "Renderer.h"
#include "Utf8.h"
#include <iostream>

void Renderer::clearScreen() const {
    std::cout << "\033[2J\033[1;1H";
}

void Renderer::moveCursor(int row, int col) const {
    std::cout << "\033[" << row + 1 << ";" << col + 1 << "H";
}

void Renderer::renderBoard(const Board &board, const Player &player) const {
    int rowsCount = board.getRows();
    int colsCount = board.getCols();
    Position playerPosition = player.getPosition();
    for (int row = 0; row < rowsCount; ++row) {
        std::u32string line;
        for (int col = 0; col < colsCount; ++col) {
            if (playerPosition.row == row && playerPosition.col == col) {
                line.push_back(U'C');
                continue;
            }
            char32_t cell = board.getCell(row, col);
            line.push_back(cell);
        }
        std::cout << Utf8::encode(line) << '\n';
    }
    std::cout.flush();
}
