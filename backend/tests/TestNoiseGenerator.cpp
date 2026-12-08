#include <iostream>
#include "../NoiseGenerator.h"

int main() {
    NoiseGenerator ng1(12345);
    NoiseGenerator ng2(12345);

    // Determinism test

    std::cout << "Values should be identical:" << '\n';
    std::cout << ng1.getNoise(2.52f, 5.5f) << '\n';
    std::cout << ng2.getNoise(2.52f, 5.5f) << '\n';

    // Seed Variation

    NoiseGenerator ng3(12345);
    NoiseGenerator ng4(12346);
    NoiseGenerator ng5(987654321);

    std::cout << "Values should be different:" << '\n';
    std::cout << ng3.getNoise(2.52f, 5.5f) << '\n';
    std::cout << ng4.getNoise(2.52f, 5.5f) << '\n';
    std::cout << ng5.getNoise(2.52f, 5.5f) << '\n';

    // Continuity


    return 0;
}