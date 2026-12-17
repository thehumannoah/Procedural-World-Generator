
#include "Application.h"

#include <iostream>
#include <string>

// UI layout
namespace {
    constexpr float PANEL_X = 710.f;
    constexpr float PANEL_WIDTH = 290.f;

    const sf::Color PANEL_COLOR(25, 31, 42);
    const sf::Color BUTTON_COLOR(52, 65, 82);
    const sf::Color ACTIVE_COLOR(35, 110, 190);
    const sf::Color TEXT_COLOR(240, 240, 240);

    bool inside(
        sf::Vector2i mouse,
        float x, float y,
        float width, float height
    ) {
        return mouse.x >= x && mouse.x <= x + width &&
               mouse.y >= y && mouse.y <= y + height;
    }
}

Application::Application()
    : window(sf::VideoMode({1000, 800}), "Procedural World Generator") {

    window.setFramerateLimit(60);

    // Load a system font
    fontLoaded = font.openFromFile(
        "/System/Library/Fonts/Supplemental/Arial.ttf"
    );

    if (!fontLoaded) {
        std::cout << "Could not load Arial font. Check the font path.\n";
    }

    config.randomizeSeed();
    generate();
}

void Application::generate() {
    config.clamp();

    generator = std::make_unique<WorldGenerator>();

    std::string worldCode =
        std::to_string(config.seed) + "-" +
        std::to_string(config.size) + "-" +
        std::to_string(static_cast<int>(config.mode));

    generator->setWorldCode(worldCode);
    generator->generateWorld();

    renderer.setWorld(generator->getWorld());

    std::cout << "Generated world: "
              << generator->getWorldCode() << "\n";
}

void Application::run() {
    while (window.isOpen()) {
        handleEvents();

        window.clear(sf::Color(30, 30, 30));

        // Draw the generated map
        renderer.draw(window);

        // Draw the control panel over the map
        drawUI();

        window.display();
    }
}

void Application::handleEvents() {
    while (const std::optional event = window.pollEvent()) {

        if (event->is<sf::Event::Closed>()) {
            window.close();
            return;
        }

        // Handle mouse clicks
        if (const auto* mouse =
            event->getIf<sf::Event::MouseButtonPressed>()) {

            if (mouse->button == sf::Mouse::Button::Left) {
                handleButtonClick(mouse->position);
            }
        }

        // Mouse wheel zoom (only over the map)
        if (const auto* wheel =
            event->getIf<sf::Event::MouseWheelScrolled>()) {

            if (sf::Mouse::getPosition(window).x < PANEL_X) {
                renderer.zoomBy(
                    wheel->delta > 0 ? 1.1f : 0.9f
                );
            }
        }
    }
}

void Application::handleButtonClick(sf::Vector2i mouse) {

    // Generation mode buttons
    if (inside(mouse, 725, 105, 80, 38)) {
        config.mode = Mode::Island;
    }
    else if (inside(mouse, 815, 105, 80, 38)) {
        config.mode = Mode::Archipelago;
    }
    else if (inside(mouse, 905, 105, 80, 38)) {
        config.mode = Mode::Continent;
    }

    // World size buttons
    else if (inside(mouse, 750, 190, 75, 40)) {
        config.size /= 2;
        config.clamp();
    }
    else if (inside(mouse, 895, 190, 75, 40)) {
        config.size *= 2;
        config.clamp();
    }

    // Generate world
    else if (inside(mouse, 745, 245, 235, 45)) {
        config.randomizeSeed();
        generate();
    }

    // View mode buttons
    else if (inside(mouse, 725, 330, 80, 40)) {
        renderer.setViewMode(ViewMode::Biome);
    }
    else if (inside(mouse, 815, 330, 80, 40)) {
        renderer.setViewMode(ViewMode::Elevation);
    }
    else if (inside(mouse, 905, 330, 80, 40)) {
        renderer.setViewMode(ViewMode::Topographic);
    }

    // Map navigation buttons
    else if (inside(mouse, 825, 445, 50, 45)) {
        renderer.pan(0, -30);
    }
    else if (inside(mouse, 825, 550, 50, 45)) {
        renderer.pan(0, 30);
    }
    else if (inside(mouse, 770, 500, 50, 45)) {
        renderer.pan(-30, 0);
    }
    else if (inside(mouse, 880, 500, 50, 45)) {
        renderer.pan(30, 0);
    }

    // Reset camera
    else if (inside(mouse, 825, 500, 50, 45)) {
        renderer.resetCamera();
    }

    // Zoom buttons
    else if (inside(mouse, 750, 625, 95, 40)) {
        renderer.zoomBy(0.8f);
    }
    else if (inside(mouse, 880, 625, 95, 40)) {
        renderer.zoomBy(1.25f);
    }

    // Print world code
    else if (inside(mouse, 745, 700, 235, 40)) {
        if (generator) {
            std::cout << "World code: "
                      << generator->getWorldCode() << "\n";
        }
    }
}

void Application::drawUI() {

    // Draw panel background
    sf::RectangleShape panel({PANEL_WIDTH, 800});
    panel.setPosition({PANEL_X, 0});
    panel.setFillColor(PANEL_COLOR);
    window.draw(panel);

    if (!fontLoaded) return;

    // Helper to draw text
    auto drawText = [&](const std::string& value,
                        float x, float y,
                        unsigned int size,
                        sf::Color color = TEXT_COLOR) {

        sf::Text text(font, value, size);
        text.setFillColor(color);
        text.setPosition({x, y});
        window.draw(text);
    };

    // Helper to draw buttons
    auto drawButton = [&](const std::string& label,
                          float x, float y,
                          float width, float height,
                          bool active = false) {

        sf::RectangleShape button({width, height});
        button.setPosition({x, y});
        button.setFillColor(active ? ACTIVE_COLOR : BUTTON_COLOR);
        button.setOutlineThickness(1);
        button.setOutlineColor(sf::Color(90, 105, 125));
        window.draw(button);

        sf::Text text(font, label, 14);
        text.setFillColor(TEXT_COLOR);

        auto bounds = text.getLocalBounds();

        text.setPosition({
            x + (width - bounds.size.x) / 2 - bounds.position.x,
            y + (height - bounds.size.y) / 2 - bounds.position.y
        });

        window.draw(text);
    };

    // Title
    drawText("WORLD GENERATOR", 735, 25, 22);
    drawText("Procedural Map Controls", 735, 55, 13,
             sf::Color(170, 180, 195));

    // Generation settings
    drawText("GENERATION MODE", 735, 85, 15);

    drawButton("Island", 725, 105, 80, 38,
               config.mode == Mode::Island);

    drawButton("Archipelago", 815, 105, 80, 38,
               config.mode == Mode::Archipelago);

    drawButton("Continent", 905, 105, 80, 38,
               config.mode == Mode::Continent);

    // World size
    drawText("WORLD SIZE", 735, 165, 15);

    drawButton("-", 750, 190, 75, 40);
    drawButton(std::to_string(config.size), 830, 190, 60, 40);
    drawButton("+", 895, 190, 75, 40);

    // Generate button
    drawButton("GENERATE NEW WORLD",
               745, 245, 235, 45, true);

    // Display options
    drawText("MAP DISPLAY", 735, 305, 15);

    drawButton("Biome", 725, 330, 80, 40,
               renderer.getViewMode() == ViewMode::Biome);

    drawButton("Elevation", 815, 330, 80, 40,
               renderer.getViewMode() == ViewMode::Elevation);

    drawButton("Topo", 905, 330, 80, 40,
               renderer.getViewMode() == ViewMode::Topographic);

    // Navigation
    drawText("MAP NAVIGATION", 735, 410, 15);

    drawButton("^", 825, 445, 50, 45);
    drawButton("<", 770, 500, 50, 45);
    drawButton("RESET", 825, 500, 50, 45);
    drawButton(">", 880, 500, 50, 45);
    drawButton("v", 825, 550, 50, 45);

    // Zoom
    drawText("ZOOM", 735, 600, 15);

    drawButton("- ZOOM", 750, 625, 95, 40);
    drawButton("+ ZOOM", 880, 625, 95, 40);

    drawText("Click buttons to control your world.",
             735, 765, 11, sf::Color(170, 180, 195));
}
