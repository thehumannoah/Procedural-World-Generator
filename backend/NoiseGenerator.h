#pragma once
#include <cstdint>

class NoiseGenerator {
    private:
        int seed;
        struct Vector2 {
            float vx;
            float vy;
        };

        std::uint32_t hash(int x, int y) const;
        
        Vector2 getGradient(int x, int y) const;
        
        float dotProduct(Vector2 v1, Vector2 v2) const;
        float lerp(float a, float b, float t) const;
        float fade(float t) const;

        float getNoiseValue(float x, float y) const;
    
    public:
        NoiseGenerator();
        NoiseGenerator(int seed);

        int getSeed() const;
        float getOctaveNoise(float x, float y) const;
};