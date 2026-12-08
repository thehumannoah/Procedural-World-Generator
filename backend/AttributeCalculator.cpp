#include "AttributeCalculator.h"
#include <cmath>


float AttributeCalculator::calculateTemperature(float elevationNorm, float latitudeNorm) const {
    float latitudeModifier = std::pow(latitudeNorm, 1.6f);
    float elevationModifier = std::fmax(0.0f, ((elevationNorm - seaLevel)/(1 - 0.4f)));
    float temperatureCelsius = (35 - (60 * latitudeModifier) - (20 * elevationModifier));
    return temperatureCelsius;
}

Biome AttributeCalculator::determineBiome(float elevationNorm, float temperature) const {
    if (elevationNorm < seaLevel) {
        if (temperature <= -2) return Biome::Glacier;
        if (elevationNorm < .25f) {
            return Biome::DeepWater;
        } else if (elevationNorm < .37f) {
            return Biome::ShallowWater;
        } else {
            return Biome::Shore;
        }
    } else {
        if (temperature <= 0) return Biome::Snow;
        if (elevationNorm < .45f) {
            return Biome::Beach;
        } else if (elevationNorm < .75f) {
            return Biome::Forest;
        } else if (elevationNorm < .92f) {
            return Biome::Mountain;
        } else {
            return Biome::MountainTop;
        }
    }
}

void AttributeCalculator::calculateAttributes(Tile& tile, float latitudeNorm) const {
    tile.temperature = calculateTemperature(tile.elevationValue, latitudeNorm);
    tile.biome = determineBiome(tile.elevationValue, tile.temperature);
}