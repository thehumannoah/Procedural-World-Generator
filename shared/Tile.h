#pragma once

enum class Biome {
    Empty,
    Glacier,
    DeepWater,
    ShallowWater,
    Shore,
    Beach,
    Forest,
    Mountain,
    MountainTop,
    Snow
};

struct Tile {
    float elevationValue = 0.0f;
    float temperature = 0.0f;
    Biome biome = Biome::Empty;
};