#include "NoiseGenerator.h"
#include <random>
#include <limits>
#include <cmath>
#include <numbers>

/* ------------------------ Custom Constructor ----------------------- */

NoiseGenerator::NoiseGenerator(int seed) {
    // Constructor generates random seed if seed = 0
    if (seed == 0) {    
        std::random_device rd;
        std::mt19937 gen(rd());
        std::uniform_int_distribution<int> dist(
            0, std::numeric_limits<int>::max()
        );
        this->seed = dist(gen);
    } else {
        this->seed = seed;
    }
}

/* ------------------------ Private Functions ------------------------ */

std::uint32_t NoiseGenerator::hash(int x, int y) const {
    // Generates hash value to recall certain seeds
    // Converts values into unsigned ints and randomizes them
    std::uint32_t ux = static_cast<std::uint32_t>(x) * 73856093U;
    std::uint32_t uy = static_cast<std::uint32_t>(y) * 19349663U;
    std::uint32_t useed = static_cast<std::uint32_t>(seed);

    // Calculates hash value
    std::uint32_t h = ux ^ uy ^ useed;

    // Additional bit-mixing for more randomness
    h ^= h >> 16;
    h *= 0x85ebca6bU;
    h ^= h >> 13;
    h *= 0xc2b2ae35U;
    h ^= h >> 16;

    return h;
}

NoiseGenerator::Vector2 NoiseGenerator::getGradient(int x, int y) const {
    // Returns a Gradient Vector for lattice corners
    // Retrieves hash value and converts it into normalized double
    double h = hash(x, y);
    double denom = std::numeric_limits<std::uint32_t>::max();
    double normalVal = h / denom;

    // Calculates angle and vector components, assigning them to Vector2 struct
    double angle = normalVal * (2 * std::numbers::pi);
    NoiseGenerator::Vector2 G = {
        .vx = static_cast<float>(std::cos(angle)),
        .vy = static_cast<float>(std::sin(angle))
    };

    return G;
}

float NoiseGenerator::dotProduct(Vector2 v1, Vector2 v2) const {
    // Calculates dot product
    return (v1.vx * v2.vx) + (v1.vy * v2.vy);
}

float NoiseGenerator::lerp(float a, float b, float t) const {
    // Calculates Linear Interpolation (lerp) for each point
    return a + (t * (b - a));
}

float NoiseGenerator::fade(float t) const {
    // Modifies t values for smoother transitions between lattice borders
    // Equation: 6t^5 - 15t^4 + 10t^3
    // Simplified: t^3(t(6t - 15) + 10)
    return (t*t*t) * (t * ((6 * t) - 15) + 10);
}

float NoiseGenerator::getNoiseValue(float x, float y) const {
    // Calculates x & y values for 4 lattice corners
    int x0 = std::floor(x);
    int x1 = x0 + 1;
    int y0 = std::floor(y);
    int y1 = y0 + 1;

    // Generates Gradient Vectors for each corner
    NoiseGenerator::Vector2 GTL = getGradient(x0, y0);
    NoiseGenerator::Vector2 GTR = getGradient(x1, y0);
    NoiseGenerator::Vector2 GBL = getGradient(x0, y1);
    NoiseGenerator::Vector2 GBR = getGradient(x1, y1);

    // Creates Displacement vectors for each corner
    NoiseGenerator::Vector2 DTL = {
        .vx = x - x0,
        .vy = y - y0
    };
    NoiseGenerator::Vector2 DTR = {
        .vx = x - x1,
        .vy = y - y0
    };
    NoiseGenerator::Vector2 DBL = {
        .vx = x - x0,
        .vy = y - y1
    };
    NoiseGenerator::Vector2 DBR = {
        .vx = x - x1,
        .vy = y - y1
    };


    // Calculates Dot Product for each set of vectors
    float NTL = dotProduct(GTL, DTL);
    float NTR = dotProduct(GTR, DTR);
    float NBL = dotProduct(GBL, DBL);
    float NBR = dotProduct(GBR, DBR);

    // Calculate Interpolation Scale values for x and y
    float tx = x - x0;
    tx = fade(tx);
    float ty = y - y0;
    ty = fade(ty);

    // Calculates Horizontal Interpolation values
    float lerpTop = lerp(NTL, NTR, tx);
    float lerpBottom = lerp(NBL, NBR, tx);
    
    // Return Final Interpolation value
    return lerp(lerpTop, lerpBottom, ty);
}

/* ------------------------ Public Functions ------------------------ */

int NoiseGenerator::getSeed() const {
    return seed;
}

float NoiseGenerator::getOctaveNoise(float x, float y) const {
    // Generates octaves of noise so that there are smaller features on large terrains
    const int octaves = 4;

    // frequency = multiplier of scale (affects lattice size for each octave)
    float frequency = 1.0;
    // amplitude = how strong the noise is (influence on total noise value)
    float amplitude = 1.0;

    // lacunarity = increases frequency (scale) for smaller features per octave
    const float lacunarity = 2.0;
    // persistence = halves amplitude for total affect on noise value
    const float persistence = .5;

    float totalNoise = 0;
    float totalAmplitude = 0;

    for (int i = 0; i < octaves; ++i) {
        totalNoise += getNoiseValue(x * frequency, y * frequency) * amplitude;
        totalAmplitude += amplitude;
        frequency *= lacunarity;
        amplitude *= persistence;
    }

    // Normalizes totalNoise for final noise value
    float noise = totalNoise / totalAmplitude;
    return (noise + 1.0f) / 2.0f;
}