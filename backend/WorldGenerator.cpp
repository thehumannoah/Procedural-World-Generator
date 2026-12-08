#include "WorldGenerator.h"
#include <cmath>

void WorldGenerator::generateNoise() {
}

void WorldGenerator::getAttributes() {
    AC.calculateAttributes(world);
}

void WorldGenerator::generateWorld() {   // TEMPORARY stub
    int n = world.getSize();
    for (int x = 0; x < n; ++x)
        for (int y = 0; y < n; ++y) {
            float dx = x - n / 2.f, dy = y - n / 2.f;
            float e = 1.f - std::sqrt(dx * dx + dy * dy) / (n / 2.f);
            Tile& t = world.getTile(x, y);
            t.elevationValue = e;
            t.biome = e < 0.2f ? Biome::DeepWater : e < 0.35f ? Biome::ShallowWater
                    : e < 0.4f ? Biome::Beach : e < 0.7f ? Biome::Forest
                    : e < 0.85f ? Biome::Mountain : Biome::MountainTop;
        }
}

const World& WorldGenerator::getWorld() const {
    return world;
}

std::string WorldGenerator::getWorldCode() const {
    return "";
}