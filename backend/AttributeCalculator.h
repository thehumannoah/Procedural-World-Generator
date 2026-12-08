#pragma once
#include "Tile.h"

class AttributeCalculator {
    private:
        static constexpr float seaLevel = 0.4f;
    
        float calculateTemperature(float elevationNorm, float latitudeNorm) const;
        Biome determineBiome(float elevationNorm, float temperature) const;
    
    public:
        void calculateAttributes(Tile& tile, float latitudeNorm) const;
};