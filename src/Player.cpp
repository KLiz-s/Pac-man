#include "Player.h"

Position Player::getPosition() const {
    return currentPosition_;
}

void Player::move(int rowOffset, int colOffset, Board& board) {
    int newRow = currentPosition_.row + rowOffset;
    int newCol = currentPosition_.col + colOffset;

    if (board.isWalkable(newRow, newCol)) {
        currentPosition_ = {newRow, newCol};
        board.collectPoint(newRow, newCol);
    }
}

void Player::resetPosition() {
    currentPosition_ = spawnPosition_;
}