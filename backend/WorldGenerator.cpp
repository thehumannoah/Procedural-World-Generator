#include "WorldGenerator.h"
#include <string>
#include <sstream>
#include <algorithm>
#include <cmath>

/* ------------------------ Private Functions ------------------------ */

void WorldGenerator::parseWorldCode(
    const std::string& code) {
       // Validate world code format
    if (std::count(code.begin(), code.end(), '-') != 2) {
        throw std::invalid_argument("Invalid world code format");
    }

    worldCode = code;

    // Extract components
    std::stringstream ss(code);
    std::string seedStr, sizeStr, modeStr;

    std::getline(ss, seedStr, '-');
    std::getline(ss, sizeStr, '-');
    std::getline(ss, modeStr, '-');

    // Validate components
    if (seedStr.empty() || seedStr.find_first_not_of("0123456789") != std::string::npos) {
        throw std::invalid_argument("Invalid seed");
    }

    if (sizeStr.empty() || sizeStr.find_first_not_of("0123456789") != std::string::npos) {
        throw std::invalid_argument("Invalid size");
    }

    if (modeStr.empty() || modeStr.find_first_not_of("0123456789") != std::string::npos) {
        throw std::invalid_argument("Invalid mode");
    }

    // Convert components to integers
    int seed = std::stoi(seedStr);
    int size = std::stoi(sizeStr);
    int modeInt = std::stoi(modeStr);

    // Validate numerical values
    if (size <= 0) {
        throw std::invalid_argument("World size must be positive");
    }

    if (modeInt < 1 || modeInt > 3) {
        throw std::invalid_argument("Invalid generation mode");
    }

    Mode mode = static_cast<Mode>(modeInt);

    worldCode = code;
    this->seed = seed;
    this->size = size;
    this->mode = mode;
}

/* ------------------------ Delegate Functions ------------------------ */

void WorldGenerator::generateNoise() {
    int size = world.getSize();
    float scale;
    switch (mode) {
        case Mode::Island:
            scale = 10.0f / size;
            break;
        case Mode::Archipelago:
            scale = 20.0f / size;
            break;
        case Mode::Continent:
            scale = 4.0f / size;
            break;
        default:
            throw std::invalid_argument("Invalid generation mode");
    }
    for (int x = 0; x < size; ++x) {
        for (int y = 0; y < size; ++y) {
            Tile& currTile = world.getTile(x, y);
            float noiseX = x * scale;
            float noiseY = y * scale;
            currTile.elevationValue = NG.getOctaveNoise(noiseX, noiseY);
        }
    }
}

void WorldGenerator::applyGenerationMode() {
    switch (mode) {
        case Mode::Island:
            generateIsland();
            break;
        case Mode::Archipelago:
            generateArchipelago();
            break;
        case Mode::Continent:
            generateContinent();
            break;
        default:
            break;
    }
}

void WorldGenerator::calculateAttributes() {
    int size = world.getSize();
    for (int x = 0; x < size; ++x) {
        for (int y = 0; y < size; ++y) {
            Tile& currTile = world.getTile(x, y);
            float latitudeNorm = (size == 1) ? 0.0f : std::abs((2.0f * y / (size - 1)) - 1.0f);
            AC.calculateAttributes(currTile, latitudeNorm);
        }
    }
}

/* ------------------------ Generation Mode Functions ------------------------ */

void WorldGenerator::generateIsland() {
    for (int x = 0; x < size; ++x) {
        for (int y = 0; y < size; ++y) {
            float xn = (size == 1) ? 0.0f :
                (2.0f * x / (size - 1)) - 1.0f;
            float yn = (size == 1) ? 0.0f :
                (2.0f * y / (size - 1)) - 1.0f;
            float d = (xn * xn) + (yn * yn);
            float falloff = .65 * d;

            Tile& currTile = world.getTile(x, y);
            float eOriginal = currTile.elevationValue;
            float eAdjusted = (eOriginal - 0.5f) * 3.0f + 0.5f;
            float eNew = eOriginal - falloff;

            currTile.elevationValue = std::clamp(eNew, 0.0f, 1.0f);
        }
    }
}

void WorldGenerator::generateArchipelago() {
    for (int x = 0; x < size; ++x) {
        for (int y = 0; y < size; ++y) {
            Tile& currTile = world.getTile(x, y);
            float eNew = currTile.elevationValue - 0.15f;
            currTile.elevationValue = std::max(0.0f, eNew);
        }
    }
}

void WorldGenerator::generateContinent() {
    for (int x = 0; x < size; ++x) {
        for (int y = 0; y < size; ++y) {
            Tile& currTile = world.getTile(x, y);
            float eNew = (currTile.elevationValue - 0.5f) * 3.0f + 0.5f;
            currTile.elevationValue = std::clamp(eNew, 0.0f, 1.0f);
        }
    }
}

/* ------------------------ Constructor ------------------------ */

WorldGenerator::WorldGenerator()
    : mode(Mode::Island), size(1000), world(size), NG(0) {
        seed = NG.getSeed();
}

/* ------------------------ Public Functions ------------------------ */

void WorldGenerator::setWorldCode(const std::string& code) {
    parseWorldCode(code);

    world = World(size);
    NG = NoiseGenerator(seed);
    seed = NG.getSeed();

    worldCode = std::to_string(seed) + "-" +
                std::to_string(size) + "-" +
                std::to_string(static_cast<int>(mode));
}

void WorldGenerator::generateWorld() {
    generateNoise();
    applyGenerationMode();
    calculateAttributes();
}

const World& WorldGenerator::getWorld() const {
    return world;
}

std::string WorldGenerator::getWorldCode() const {
    return worldCode;
}