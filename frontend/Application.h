
#pragma once

#include <memory>
#include <SFML/Graphics.hpp>

#include "MapConfig.h"
#include "WorldGenerator.h"
#include "WorldRenderer.h"

class Application {
public:
    Application();
    void run();

private:
    void generate();
    void handleEvents();
    void handleButtonClick(sf::Vector2i mousePosition);
    void drawUI();

    sf::RenderWindow window;
    MapConfig config;
    std::unique_ptr<WorldGenerator> generator;
    WorldRenderer renderer;

    sf::Font font;
    bool fontLoaded = false;
};
