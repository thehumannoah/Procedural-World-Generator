#pragma once
#include "Tile.h"
#include "World.h"

class AttributeCalculator {
    public:
        float calculateTemperature(float elevationNorm, float latitudeNorm) const;
        Biome determineBiome(float elevationNorm, float temperature) const;
        void calculateAttributes(World& world) const;
};