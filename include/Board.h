#pragma once

#include "Position.h"

#include <string>
#include <vector>

class Board {
private:
    std::vector<std::u32string> cells_;

    Position playerSpawn_{-1, -1};

    std::vector<Position> ghostSpawns_;

    int collectiblesCount_ = 0;

    static bool isWall(char32_t cell);

    static bool isCollectible(char32_t cell);

public:
    bool loadFromFile(
        const std::string& filePath,
        std::string& errorMessage
    );

    bool isInside(int row, int col) const;

    bool isWalkable(int row, int col) const;

    char32_t getCell(int row, int col) const;

    bool collectPoint(int row, int col);

    bool hasCollectibles() const;

    int getRows() const;
    int getCols() const;

    Position getPlayerSpawn() const;

    const std::vector<Position>& getGhostSpawns() const;
};
