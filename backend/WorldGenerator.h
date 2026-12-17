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
        int seed;
        int size;
        Mode mode;

        World world;
        NoiseGenerator NG;
        AttributeCalculator AC;

        void parseWorldCode(const std::string& code);

        void generateNoise();
        void applyGenerationMode();
        void calculateAttributes();

        void generateIsland();
        void generateArchipelago();
        void generateContinent();

    public:
        WorldGenerator();
        void setWorldCode(const std::string& code);

        void generateWorld();
        const World& getWorld() const;
        std::string getWorldCode() const;
};