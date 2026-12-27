#pragma once
#include "Position.h"
#include "Board.h"

class Player {
public:
    Player(Position spawnPosition)
        : spawnPosition_(spawnPosition), currentPosition_(spawnPosition) {}
    Position getPosition() const;
    void move(int rowOffset, int colOffset, Board& board);
    void resetPosition();
private:
    Position spawnPosition_;
    Position currentPosition_;
};
