#pragma once
#include <random>
#include "WorldGenerator.h"   // for Mode

struct MapConfig {
    int  seed = 0;
    int  size = 256;
    Mode mode = Mode::Island;

    static constexpr int kMinSize = 32;
    static constexpr int kMaxSize = 1024;

    bool isValid() const { return size >= kMinSize && size <= kMaxSize; }
    void clamp() { size = size < kMinSize ? kMinSize : (size > kMaxSize ? kMaxSize : size); }
    void randomizeSeed() {
    seed = static_cast<int>(std::random_device{}() & 0x7fffffff);
}
};