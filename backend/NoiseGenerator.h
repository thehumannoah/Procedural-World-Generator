#pragma once
#include <cstdint>

class NoiseGenerator {
    private:
        int seed;
        struct Vector2 {
            float vx;
            float vy;
        };

        Vector2 getGradient(int x, int y) const;
        std::uint32_t hash(int x, int y) const;
        float dotProduct(Vector2 v1, Vector2 v2) const;
        float lerp(float a, float b, float t) const;
        float fade(float t) const;
    
    public:
        NoiseGenerator() : seed(0) {}
        NoiseGenerator(int seed) : seed(seed) {}

        float getNoise(float x, float y) const;
        float getOctaveNoise(float x, float y) const;
        void setSeed(int seed);
};