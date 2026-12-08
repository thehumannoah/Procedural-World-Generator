#pragma once
#include <optional>
#include <SFML/Graphics.hpp>
#include "World.h"

enum class ViewMode { Biome, Elevation, Topographic };

// Read-only view of a World. Builds one cached texture per world/view,
// so draw() is just one sprite per frame.
class WorldRenderer {
public:
    // NOTE: World::getTile is non-const; add a const overload in World.h
    // and this can take const World&.
    void setWorld(const World& world);          // rebuilds the texture
    void setViewMode(ViewMode mode);      // rebuilds the texture
    ViewMode getViewMode() const { return view; }

    void draw(sf::RenderWindow& window);

    void zoomBy(float factor);            // e.g. 1.1f / 0.9f
    void pan(float dxTiles, float dyTiles);
    void resetCamera();

private:
    void rebuild();

    const World* world = nullptr;
    ViewMode view = ViewMode::Biome;
    sf::Texture texture;
    std::optional<sf::Sprite> sprite;     // SFML 3 sprites need a texture at construction
    sf::Vector2f center{0.f, 0.f};
    float zoom = 1.f;
};