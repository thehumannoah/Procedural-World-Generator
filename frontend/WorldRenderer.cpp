#include "WorldRenderer.h"
#include <algorithm>

namespace {
sf::Color biomeColor(Biome b) {
    switch (b) {
        case Biome::DeepWater:    return {0, 60, 180};
        case Biome::ShallowWater: return {30, 110, 210};
        case Biome::Shore:        return {90, 170, 230};
        case Biome::Beach:        return {200, 180, 110};
        case Biome::Forest:       return {50, 120, 30};
        case Biome::Mountain:     return {130, 130, 125};
        case Biome::MountainTop:  return {245, 245, 245};
        case Biome::Glacier:      return {185, 220, 235};
        case Biome::Snow:         return {245, 249, 255};
        case Biome::Empty:        default: return {255, 0, 255}; // magenta = unassigned
    }
}

sf::Color elevationColor(float e) {
    e = std::clamp(e, 0.f, 1.f);
    auto v = static_cast<std::uint8_t>(e * 255.f);
    return {v, v, v};
}

constexpr int kContourBands = 20;
int band(float e) { return static_cast<int>(std::clamp(e, 0.f, 1.f) * kContourBands); }
}

void WorldRenderer::setWorld(const World& w) {
    world = &w;
    resetCamera();
    rebuild();
}

void WorldRenderer::setViewMode(ViewMode mode) {
    view = mode;
    rebuild();
}

void WorldRenderer::rebuild() {
    if (!world) return;
    const int n = world->getSize();
    sf::Image img({static_cast<unsigned>(n), static_cast<unsigned>(n)}, sf::Color::Black);

    for (int x = 0; x < n; ++x) {
        for (int y = 0; y < n; ++y) {
            const Tile& t = world->getTile(x, y);
            sf::Color c;
            switch (view) {
                case ViewMode::Biome:     c = biomeColor(t.biome); break;
                case ViewMode::Elevation: c = elevationColor(t.elevationValue); break;
                case ViewMode::Topographic: {
                    c = biomeColor(t.biome);
                    int b = band(t.elevationValue);
                    bool edge = (x + 1 < n && band(world->getTile(x + 1, y).elevationValue) != b) ||
                                (y + 1 < n && band(world->getTile(x, y + 1).elevationValue) != b);
                    if (edge) c = {40, 30, 20};
                    break;
                }
            }
            img.setPixel({static_cast<unsigned>(x), static_cast<unsigned>(y)}, c);
        }
    }

    if (!texture.loadFromImage(img)) return;
    texture.setSmooth(false);
    sprite.emplace(texture);   // x = column, y = row; matches getTile(x, y)
}

void WorldRenderer::draw(sf::RenderWindow& window) {
    if (!world || !sprite) return;
    const int n = world->getSize();
    sf::Vector2f win(window.getSize());
    float scale = std::min(win.x, win.y) / static_cast<float>(n) * zoom;
    window.setView(sf::View(center, {win.x / scale, win.y / scale}));
    window.draw(*sprite);
    window.setView(window.getDefaultView());   // restore for any UI drawn later
}

void WorldRenderer::zoomBy(float factor) { zoom = std::clamp(zoom * factor, 0.25f, 16.f); }
void WorldRenderer::pan(float dx, float dy) { center += sf::Vector2f(dx, dy) / zoom; }
void WorldRenderer::resetCamera() {
    zoom = 1.f;
    if (world) center = {world->getSize() / 2.f, world->getSize() / 2.f};
}