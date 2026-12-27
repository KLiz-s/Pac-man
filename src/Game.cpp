#include "Game.h"
#include <iostream>

bool Game::loadLevel(const std::string& path) {
    std::string errorMessage;
    if (!board_.loadFromFile(path, errorMessage)) {
        std::cerr << "Error loading level: " << errorMessage << std::endl;
        player_.reset();
        return false;
    }
    player_.emplace(board_.getPlayerSpawn()); //load real player spawn position from the board
    return true;
}

void Game::run() {
    // Implementation for running the game
}