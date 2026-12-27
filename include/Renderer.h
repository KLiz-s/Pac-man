#pragma once

#include "Board.h"

class Renderer {
public:
    void clearScreen() const;

    void moveCursor(int row, int col) const;

    void renderBoard(const Board& board) const;
};