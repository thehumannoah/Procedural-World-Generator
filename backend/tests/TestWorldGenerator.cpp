#include "WorldGenerator.h"
#include <iostream>
#include <stdexcept>
#include <cmath>
#include <array>
#include <string>
#include <fstream>

void require(bool condition, const std::string& message) {
    if (!condition) throw std::runtime_error(message);
}

constexpr int testSize = 128;

void inspectWorld(const World& world) {
    require(world.getSize() == testSize, "Incorrect world size");
    std::array<int, 10> counts{};
    int land = 0;
    float minElevation = 1.0f, maxElevation = 0.0f;
    for (int x = 0; x < world.getSize(); ++x) {
        for (int y = 0; y < world.getSize(); ++y) {
            const Tile& tile = world.getTile(x, y);
            float e = tile.elevationValue;
            require(std::isfinite(e) && e >= 0 && e <= 1, "Invalid elevation");
            require(std::isfinite(tile.temperature) && tile.temperature >= -45.01f && tile.temperature <= 35.01f, "Invalid temperature");
            int biome = static_cast<int>(tile.biome);
            require(biome > 0 && biome < static_cast<int>(counts.size()), "Invalid or empty biome");
            ++counts[biome];
            if (e >= 0.4f) ++land;
            if (e < minElevation) minElevation = e;
            if (e > maxElevation) maxElevation = e;
        }
    }
    const char* names[] = {"Empty", "Glacier", "DeepWater", "ShallowWater", "Shore", "Beach", "Forest", "Mountain", "MountainTop", "Snow"};
    int total = testSize * testSize;
    std::cout << "  Elevation range: " << minElevation << " to " << maxElevation << '\n';
    std::cout << "  Land: " << 100.0 * land / total << "% | Water: " << 100.0 * (total-land) / total << "%\n";
    for (int i = 1; i < 10; ++i) std::cout << "  " << names[i] << ": " << counts[i] << '\n';
}

// P6 PPM: one RGB pixel per tile, written in row-major image order.
std::array<unsigned char, 3> biomeColor(Biome biome) {
    switch (biome) {
        case Biome::Glacier:      return {185, 220, 235};
        case Biome::DeepWater:    return {24, 53, 100};
        case Biome::ShallowWater: return {42, 105, 157};
        case Biome::Shore:        return {87, 169, 181};
        case Biome::Beach:        return {224, 207, 151};
        case Biome::Forest:       return {65, 125, 68};
        case Biome::Mountain:     return {124, 119, 110};
        case Biome::MountainTop:  return {220, 220, 214};
        case Biome::Snow:         return {245, 249, 255};
        default:                 return {255, 0, 255};
    }
}

void exportPPM(const World& world, const std::string& filename) {
    std::ofstream out(filename, std::ios::binary);
    require(out.is_open(), "Cannot open " + filename);
    const int size = world.getSize();
    out << "P6\n" << size << ' ' << size << "\n255\n";
    for (int y = 0; y < size; ++y) {
        for (int x = 0; x < size; ++x) {
            const auto rgb = biomeColor(world.getTile(x, y).biome);
            out.write(reinterpret_cast<const char*>(rgb.data()), 3);
        }
    }
    out.close();
    require(static_cast<bool>(out), "Cannot write " + filename);
    std::cout << "  Exported " << filename << '\n';
}

bool sameWorld(const World& a, const World& b) {
    if (a.getSize() != b.getSize()) return false;
    for (int x = 0; x < a.getSize(); ++x) {
        for (int y = 0; y < a.getSize(); ++y) {
            const Tile& t = a.getTile(x, y);
            const Tile& u = b.getTile(x, y);
            if (t.elevationValue != u.elevationValue || t.temperature != u.temperature || t.biome != u.biome) return false;
        }
    }
    return true;
}

int main() {
    int failures = 0;
    auto test = [&](const std::string& name, auto action) {
        try { action(); std::cout << "[PASS] " << name << "\n\n"; }
        catch (const std::exception& e) { ++failures; std::cerr << "[FAIL] " << name << ": " << e.what() << "\n\n"; }
    };
    WorldGenerator wg;
    WorldGenerator other;
    for (int mode = 1; mode <= 3; ++mode) {
        std::string code = "12345-128-" + std::to_string(mode);
        test("Generate mode " + std::to_string(mode), [&] {
            wg.setWorldCode(code);
            wg.generateWorld();
            require(wg.getWorldCode() == code, "Incorrect world code");
            inspectWorld(wg.getWorld());
            if (mode == 1) {
                const World& w = wg.getWorld();
                for (int i = 0; i < testSize; ++i) {
                    require(w.getTile(0,i).elevationValue < 0.4f && w.getTile(testSize-1,i).elevationValue < 0.4f && w.getTile(i,0).elevationValue < 0.4f && w.getTile(i,testSize-1).elevationValue < 0.4f, "Island border contains land");
                }
            }
        });
        test("Reproduce mode " + std::to_string(mode), [&] {
            wg.setWorldCode(code); wg.generateWorld();
            other.setWorldCode(code); other.generateWorld();
            require(sameWorld(wg.getWorld(), other.getWorld()), "Same code produced different worlds");
            wg.generateWorld();
            require(sameWorld(wg.getWorld(), other.getWorld()), "Repeated generation changed world");
        });
    }
    // Larger previews, independent of the numerical tests above.
    const std::array<std::string, 3> filenames = {
        "Island.ppm", "Archipelago.ppm", "Continent.ppm"
    };
    constexpr int previewSize = 1000;
    for (int mode = 1; mode <= 3; ++mode) {
        test("Export " + filenames[mode - 1], [&] {
            wg.setWorldCode("12345-" + std::to_string(previewSize) + "-" + std::to_string(mode));
            wg.generateWorld();
            exportPPM(wg.getWorld(), filenames[mode - 1]);
        });
    }
    test("Different seeds", [&] {
        wg.setWorldCode("12345-128-3"); wg.generateWorld();
        other.setWorldCode("98765-128-3"); other.generateWorld();
        require(!sameWorld(wg.getWorld(), other.getWorld()), "Different seeds produced identical worlds");
    });
    test("Random seed and reproduction", [&] {
        wg.setWorldCode("0-128-1"); wg.generateWorld();
        std::string code = wg.getWorldCode();
        std::cout << "  Random world code: " << code << '\n';
        require(std::stoi(code.substr(0, code.find('-'))) > 0, "Random seed was not recorded");
        other.setWorldCode(code); other.generateWorld();
        require(sameWorld(wg.getWorld(), other.getWorld()), "Random world cannot be reproduced");
    });
    for (const std::string code : {"12345-0-1", "12345-128-4", "12345-128", "12345--1", "abc-128-1", "12345-128abc-1", "12345-128-1-2", "12345-128-", "999999999999999999-128-1"}) {
        test("Reject " + code, [&] {
            bool rejected = false;
            try { wg.setWorldCode(code); }
            catch (const std::invalid_argument&) { rejected = true; }
            catch (const std::out_of_range&) { rejected = true; }
            require(rejected, "Invalid code was accepted");
        });
    }
    test("Single tile world", [&] {
        wg.setWorldCode("12345-1-1"); wg.generateWorld();
        require(wg.getWorld().getSize() == 1, "Incorrect size");
        const Tile& t = wg.getWorld().getTile(0,0);
        require(std::isfinite(t.elevationValue) && std::isfinite(t.temperature), "Non-finite tile values");
    });
    std::cout << failures << " test(s) failed.\n";
    return failures == 0 ? 0 : 1;
}
