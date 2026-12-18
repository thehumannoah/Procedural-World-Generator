
#include "Application.h"

#include <iostream>
#include <string>
#include <limits>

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

    #ifdef _WIN32
    fontLoaded = font.openFromFile(
        "C:/Windows/Fonts/arial.ttf"
    );
    #elif defined(__APPLE__)
    fontLoaded = font.openFromFile(
        "/System/Library/Fonts/Supplemental/Arial.ttf"
    );
    #endif

    if (!fontLoaded) {
        std::cout << "Could not load Arial font. Check the font path.\n";
    }

    config.randomizeSeed();

    // Ensure the seed is a nonnegative integer.
    config.seed = static_cast<int>(
        static_cast<unsigned int>(config.seed) & 0x7fffffffU
    );

    seedInput = std::to_string(config.seed);

    generate();
}

void Application::generate() {
    config.clamp();

    // Validate the entered seed.
    try {
        if (seedInput.empty()) {
            seedError = "Enter a seed first.";
            return;
        }

        long long enteredSeed = std::stoll(seedInput);

        if (enteredSeed < 0 ||
            enteredSeed > std::numeric_limits<int>::max()) {
            seedError = "Seed must be 0 to 2147483647.";
            return;
        }

        config.seed = static_cast<int>(enteredSeed);
    }
    catch (...) {
        seedError = "Invalid seed.";
        return;
    }

    seedError.clear();

    generator = std::make_unique<WorldGenerator>();

    std::string worldCode =
        std::to_string(config.seed) + "-" +
        std::to_string(config.size) + "-" +
        std::to_string(static_cast<int>(config.mode));

    generator->setWorldCode(worldCode);
    generator->generateWorld();

    renderer.setWorld(generator->getWorld());

    // Display the seed actually stored by the generator.
    std::string generatedCode = generator->getWorldCode();
    seedInput = generatedCode.substr(0, generatedCode.find('-'));

    std::cout << "Generated world: "
              << generator->getWorldCode() << "\n";
}

void Application::run() {
    while (window.isOpen()) {
        handleEvents();

        window.clear(sf::Color(30, 30, 30));

        renderer.draw(window);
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

        // Handle typed characters.
        if (const auto* text =
            event->getIf<sf::Event::TextEntered>()) {
            handleTextInput(*text);
        }

        // Handle mouse clicks.
        if (const auto* mouse =
            event->getIf<sf::Event::MouseButtonPressed>()) {

            if (mouse->button == sf::Mouse::Button::Left) {
                handleButtonClick(mouse->position);
            }
        }

        // Mouse wheel zoom (only over the map).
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

void Application::handleTextInput(
    const sf::Event::TextEntered& event
) {
    if (!seedInputActive) {
        return;
    }

    // Backspace.
    if (event.unicode == 8) {
        if (!seedInput.empty()) {
            seedInput.pop_back();
        }
    }

    // Allow numbers only.
    else if (event.unicode >= '0' &&
             event.unicode <= '9' &&
             seedInput.size() < 10) {

        seedInput += static_cast<char>(event.unicode);
    }

    seedError.clear();
}

void Application::handleButtonClick(sf::Vector2i mouse) {

    // Clicking outside the seed box removes text focus.
    seedInputActive = false;

    // Generation mode buttons.
    if (inside(mouse, 725, 105, 80, 38)) {
        config.mode = Mode::Island;
    }
    else if (inside(mouse, 815, 105, 80, 38)) {
        config.mode = Mode::Archipelago;
    }
    else if (inside(mouse, 905, 105, 80, 38)) {
        config.mode = Mode::Continent;
    }

    // World size buttons.
    else if (inside(mouse, 750, 190, 75, 40)) {
        config.size /= 2;
        config.clamp();
    }
    else if (inside(mouse, 895, 190, 75, 40)) {
        config.size *= 2;
        config.clamp();
    }

    // Seed input box.
    else if (inside(mouse, 735, 265, 150, 40)) {
        seedInputActive = true;
        seedError.clear();
    }

    // Random seed button.
    else if (inside(mouse, 895, 265, 85, 40)) {
        config.randomizeSeed();

        config.seed = static_cast<int>(
            static_cast<unsigned int>(config.seed) & 0x7fffffffU
        );

        seedInput = std::to_string(config.seed);
        seedError.clear();
    }

    // Generate world using the entered seed.
    else if (inside(mouse, 745, 320, 235, 45)) {
        generate();
    }

    // View mode buttons.
    else if (inside(mouse, 725, 410, 80, 40)) {
        renderer.setViewMode(ViewMode::Biome);
    }
    else if (inside(mouse, 815, 410, 80, 40)) {
        renderer.setViewMode(ViewMode::Elevation);
    }
    else if (inside(mouse, 905, 410, 80, 40)) {
        renderer.setViewMode(ViewMode::Topographic);
    }

    // Map navigation buttons.
    else if (inside(mouse, 825, 500, 50, 45)) {
        renderer.pan(0, -30);
    }
    else if (inside(mouse, 825, 600, 50, 45)) {
        renderer.pan(0, 30);
    }
    else if (inside(mouse, 770, 550, 50, 45)) {
        renderer.pan(-30, 0);
    }
    else if (inside(mouse, 880, 550, 50, 45)) {
        renderer.pan(30, 0);
    }
    else if (inside(mouse, 825, 550, 50, 45)) {
        renderer.resetCamera();
    }

    // Zoom buttons.
    else if (inside(mouse, 750, 680, 95, 40)) {
        renderer.zoomBy(0.8f);
    }
    else if (inside(mouse, 880, 680, 95, 40)) {
        renderer.zoomBy(1.25f);
    }
}

void Application::drawUI() {

    // Panel background.
    sf::RectangleShape panel({PANEL_WIDTH, 800});
    panel.setPosition({PANEL_X, 0});
    panel.setFillColor(PANEL_COLOR);
    window.draw(panel);

    if (!fontLoaded) return;

    // Helper to draw text.
    auto drawText = [&](const std::string& value,
                        float x, float y,
                        unsigned int size,
                        sf::Color color = TEXT_COLOR) {

        sf::Text text(font, value, size);
        text.setFillColor(color);
        text.setPosition({x, y});
        window.draw(text);
    };

    // Helper to draw buttons.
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

    // Title.
    drawText("WORLD GENERATOR", 735, 25, 22);
    drawText("Procedural Map Controls", 735, 55, 13,
             sf::Color(170, 180, 195));

    // Generation mode.
    drawText("GENERATION MODE", 735, 85, 15);

    drawButton("Island", 725, 105, 80, 38,
               config.mode == Mode::Island);

    drawButton("Archipelago", 815, 105, 80, 38,
               config.mode == Mode::Archipelago);

    drawButton("Continent", 905, 105, 80, 38,
               config.mode == Mode::Continent);

    // World size.
    drawText("WORLD SIZE", 735, 165, 15);

    drawButton("-", 750, 190, 75, 40);
    drawButton(std::to_string(config.size), 830, 190, 60, 40);
    drawButton("+", 895, 190, 75, 40);

    // Seed controls.
    drawText("WORLD SEED", 735, 235, 15);

    sf::RectangleShape seedBox({150, 40});
    seedBox.setPosition({735, 265});
    seedBox.setFillColor(
        seedInputActive
            ? sf::Color(45, 65, 90)
            : BUTTON_COLOR
    );
    seedBox.setOutlineThickness(2);
    seedBox.setOutlineColor(
        seedInputActive
            ? ACTIVE_COLOR
            : sf::Color(90, 105, 125)
    );
    window.draw(seedBox);

    sf::Text seedText(font, seedInput, 16);
    seedText.setFillColor(TEXT_COLOR);
    seedText.setPosition({745, 273});
    window.draw(seedText);

    drawButton("Random", 895, 265, 85, 40);

    if (!seedError.empty()) {
        drawText(seedError, 735, 305, 10,
                 sf::Color(255, 100, 100));
    }

    // Generate button.
    drawButton("GENERATE NEW WORLD",
               745, 320, 235, 45, true);

    // Display options.
    drawText("MAP DISPLAY", 735, 385, 15);

    drawButton("Biome", 725, 410, 80, 40,
               renderer.getViewMode() == ViewMode::Biome);

    drawButton("Elevation", 815, 410, 80, 40,
               renderer.getViewMode() == ViewMode::Elevation);

    drawButton("Topo", 905, 410, 80, 40,
               renderer.getViewMode() == ViewMode::Topographic);

    // Navigation.
    drawText("MAP NAVIGATION", 735, 470, 15);

    drawButton("^", 825, 500, 50, 45);
    drawButton("<", 770, 550, 50, 45);
    drawButton("RESET", 825, 550, 50, 45);
    drawButton(">", 880, 550, 50, 45);
    drawButton("v", 825, 600, 50, 45);

    // Zoom.
    drawText("ZOOM", 735, 655, 15);

    drawButton("- ZOOM", 750, 680, 95, 40);
    drawButton("+ ZOOM", 880, 680, 95, 40);

    drawText("Click buttons to control your world.",
             735, 765, 11, sf::Color(170, 180, 195));
}
