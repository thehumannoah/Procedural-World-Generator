#pragma once
#include <memory>
#include <SFML/Graphics.hpp>
#include "MapConfig.h"
#include "WorldGenerator.h"
#include "WorldRenderer.h"

// Owns the window, config, generator and renderer. Input + main loop live here.
class Application {
public:
    Application();
    void run();

private:
    void handleEvents();
    void handleHeldKeys(float dt);
    void generate();                 // build a new WorldGenerator from config

    sf::RenderWindow window;
    MapConfig config;
    std::unique_ptr<WorldGenerator> generator;   // WorldGenerator has no default ctor
    WorldRenderer renderer;
};