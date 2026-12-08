#include "WorldGenerator.h"
#include <string>
#include <sstream>

WorldGenerator::WorldGenerator(std::string worldCode) {
    std::stringstream ss(worldCode);
    
}

void WorldGenerator::generateNoise() {
    int size = world.getSize();
    float scale = 10.0f / size;
    for (int x = 0; x < size; ++x) {
        for (int y = 0; y < size; ++y) {
            Tile& currTile = world.getTile(x, y);
            float noiseX = x * scale;
            float noiseY = y * scale;
            currTile.elevationValue = NG.getOctaveNoise(noiseX, noiseY);
        }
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

void WorldGenerator::generateWorld() {
    generateNoise();
    calculateAttributes();
}

const World& WorldGenerator::getWorld() const {
    return world;
}

std::string WorldGenerator::getWorldCode() const {
    return worldCode;
}