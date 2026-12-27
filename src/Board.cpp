#include "Board.h"
#include "Utf8.h"

#include <fstream>
#include <stdexcept>
#include <vector>


bool Board::isWall(char32_t cell) {
    switch (cell) {
        case U'━':
        case U'┃':
        case U'┏':
        case U'┓':
        case U'┗':
        case U'┛':
        case U'┣':
        case U'┫':
        case U'┳':
        case U'┻':
        case U'╋':
            return true;

        default:
            return false;
    }
}


bool Board::isCollectible(char32_t cell) {
    return cell == U'·' || cell == U'●';
}


bool Board::loadFromFile(const std::string& filePath, std::string& errorMessage) {
    std::ifstream file(filePath);

    if (!file.is_open()) {
        errorMessage = "Could not open map file: " + filePath;
        return false;
    }

    std::vector<std::u32string> loadedCells;
    std::vector<Position> loadedGhostSpawns;

    Position loadedPlayerSpawn{-1, -1};

    int loadedCollectibles = 0;
    int expectedCols = -1;
    int playerSpawnCount = 0;

    std::string line;
    int currentRow = 0;

    try {
        while (std::getline(file, line)) {

            std::u32string decodedLine = Utf8::decode(line);

            if (expectedCols == -1) {
                expectedCols = static_cast<int>(
                    decodedLine.size()
                );
            }
            else if (static_cast<int>(decodedLine.size()) != expectedCols) {
                errorMessage = "Invalid map: rows have different lengths.";
                return false;
            }

            for (int col = 0; col < static_cast<int>(decodedLine.size()); ++col) {

                char32_t& cell = decodedLine[col];

                if (cell == U'P') {
                    ++playerSpawnCount;

                    if (playerSpawnCount > 1) {
                        errorMessage = "Map contains multiple player spawns.";
                        return false;
                    }

                    loadedPlayerSpawn = {currentRow, col};
                    cell = U' ';
                }

                else if (cell == U'G') {
                    loadedGhostSpawns.push_back(
                        {currentRow, col}
                    );

                    cell = U' ';
                }

                else if (isCollectible(cell)) {
                    ++loadedCollectibles;
                }

                else if (cell != U' ' && !isWall(cell)) {
                    errorMessage = "Invalid character in map.";
                    return false;
                }
            }

            loadedCells.push_back(decodedLine);
            ++currentRow;
        }
    }
    catch (const std::runtime_error& error) {
        errorMessage = std::string("Map encoding error: ") + error.what();
        return false;
    }

    if (loadedCells.empty() || expectedCols <= 0) {
        errorMessage = "Map is empty.";
        return false;
    }

    if (playerSpawnCount != 1) {
        errorMessage = "Map must contain exactly one player spawn.";
        return false;
    }

    cells_ = std::move(loadedCells);
    playerSpawn_ = loadedPlayerSpawn;
    ghostSpawns_ = std::move(loadedGhostSpawns);
    collectiblesCount_ = loadedCollectibles;

    return true;
}


bool Board::isInside(int row, int col) const {
    return row >= 0 &&
           col >= 0 &&
           row < getRows() &&
           col < getCols();
}


bool Board::isWalkable(int row, int col) const {
    if (!isInside(row, col)) {
        return false;
    }

    return !isWall(cells_[row][col]);
}


char32_t Board::getCell(int row, int col) const {
    if (!isInside(row, col)) {
        return U'\0';
    }

    return cells_[row][col];
}


bool Board::collectPoint(int row, int col) {
    if (!isInside(row, col)) {
        return false;
    }

    if (!isCollectible(cells_[row][col])) {
        return false;
    }

    cells_[row][col] = U' ';
    --collectiblesCount_;

    return true;
}


bool Board::hasCollectibles() const {
    return collectiblesCount_ > 0;
}


int Board::getRows() const {
    return static_cast<int>(cells_.size());
}


int Board::getCols() const {
    if (cells_.empty()) {
        return 0;
    }

    return static_cast<int>(cells_[0].size());
}


Position Board::getPlayerSpawn() const {
    return playerSpawn_;
}


const std::vector<Position>& Board::getGhostSpawns() const {
    return ghostSpawns_;
}
