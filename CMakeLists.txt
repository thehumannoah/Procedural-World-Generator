cmake_minimum_required(VERSION 3.21)
project(ProceduralWorldGenerator LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)          # backend uses <numbers> and designated initializers
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(SFML 3 COMPONENTS Graphics REQUIRED)

# Expected layout: backend/  shared/  frontend/  (this CMakeLists at the repo root)
add_executable(worldgen
    backend/AttributeCalculator.cpp
    backend/NoiseGenerator.cpp
    backend/WorldGenerator.cpp
    frontend/main.cpp
    frontend/Application.cpp
    frontend/WorldRenderer.cpp)

target_include_directories(worldgen PRIVATE backend shared frontend)
target_link_libraries(worldgen PRIVATE SFML::Graphics)