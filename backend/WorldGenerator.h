#pragma once
#include <string>
#include "World.h"
#include "NoiseGenerator.h"
#include "AttributeCalculator.h"

enum class Mode {
    Island = 1,
    Archipelago = 2,
    Continent = 3
};

class WorldGenerator {
    private:
        std::string worldCode;
        Mode mode;
        World world;
        NoiseGenerator NG;
        AttributeCalculator AC;
    
        void generateNoise();
        void calculateAttributes();

    public:
        WorldGenerator();
        WorldGenerator(std::string worldCode);

        void generateWorld();
        const World& getWorld() const;
        std::string getWorldCode() const;
};