#include "Application.h"
#include <iostream>

Application::Application()
    : window(sf::VideoMode({1000, 800}), "Procedural World Generator") {
    window.setFramerateLimit(60);
    config.randomizeSeed();
    generate();
}

void Application::generate() {
    config.clamp();
    generator = std::make_unique<WorldGenerator>(config.seed, config.size, config.mode);
    generator->generateWorld();
    renderer.setWorld(generator->getWorld());
}

void Application::run() {
    sf::Clock clock;
    while (window.isOpen()) {
        handleEvents();
        handleHeldKeys(clock.restart().asSeconds());
        window.clear(sf::Color(30, 30, 30));
        renderer.draw(window);
        window.display();
    }
}

void Application::handleEvents() {
    while (const std::optional event = window.pollEvent()) {
        if (event->is<sf::Event::Closed>()) { window.close(); return; }

        if (const auto* key = event->getIf<sf::Event::KeyPressed>()) {
            using K = sf::Keyboard::Key;
            switch (key->code) {
                case K::Num1: renderer.setViewMode(ViewMode::Biome); break;
                case K::Num2: renderer.setViewMode(ViewMode::Elevation); break;
                case K::Num3: renderer.setViewMode(ViewMode::Topographic); break;
                case K::R:    config.randomizeSeed(); generate(); break;
                case K::M:
                    config.mode = static_cast<Mode>((static_cast<int>(config.mode) + 1) % 3);
                    generate(); break;
                case K::Equal: config.size *= 2; generate(); break;   // bigger map
                case K::Hyphen: config.size /= 2; generate(); break;  // smaller map
                case K::C: std::cout << "World code: " << generator->getWorldCode() << "\n"; break;
                case K::Home: renderer.resetCamera(); break;
                case K::Escape: window.close(); return;
                default: break;
            }
        }
        if (const auto* wheel = event->getIf<sf::Event::MouseWheelScrolled>())
            renderer.zoomBy(wheel->delta > 0 ? 1.1f : 0.9f);
    }
}

void Application::handleHeldKeys(float dt) {
    using K = sf::Keyboard::Key;
    float speed = 100.f * dt, dx = 0, dy = 0;
    if (sf::Keyboard::isKeyPressed(K::A) || sf::Keyboard::isKeyPressed(K::Left))  dx -= speed;
    if (sf::Keyboard::isKeyPressed(K::D) || sf::Keyboard::isKeyPressed(K::Right)) dx += speed;
    if (sf::Keyboard::isKeyPressed(K::W) || sf::Keyboard::isKeyPressed(K::Up))    dy -= speed;
    if (sf::Keyboard::isKeyPressed(K::S) || sf::Keyboard::isKeyPressed(K::Down))  dy += speed;
    if (dx != 0 || dy != 0) renderer.pan(dx, dy);
}