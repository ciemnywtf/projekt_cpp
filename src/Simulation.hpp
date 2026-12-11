// src/Simulation.hpp
// c++20 / Simulation class declaration / standard library / macOS & Windows

#pragma once

#include <cstdint>
#include <random>
#include <vector>

enum class Material : std::uint8_t {
    Empty = 0,
    Sand,
    Water,
    Stone
};

struct Cell {
    Material type = Material::Empty;
    std::uint8_t shade = 0;
    bool updated = false;
};

class Simulation {
public:
    Simulation(int width, int height);

    void paintCircle(int centerX, int centerY, int radius, Material material);
    void clear();
    void step();
    void renderPixels(std::vector<std::uint32_t>& outPixels) const;

    int width() const { return width_; }
    int height() const { return height_; }

private:
    int width_;
    int height_;
    std::vector<Cell> grid_;
    std::mt19937 rng_;
    bool scanLeftToRight_ = true;

    bool inBounds(int x, int y) const;
    int index(int x, int y) const;
    void moveCell(int fromX, int fromY, int toX, int toY);
    void updateSand(int x, int y);
    void updateWater(int x, int y);
    std::uint8_t randomShade();
};
