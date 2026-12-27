#pragma once
#include "Board.h"
#include "Input.h"
#include "Player.h"
#include "Renderer.h"
#include <optional>
#include <string>

class Game {
public:
    void run();

    bool loadLevel(const std::string& path);
private:
    Board board_;
    std::optional<Player> player_;
    Input input_;
    Renderer renderer_;
};
