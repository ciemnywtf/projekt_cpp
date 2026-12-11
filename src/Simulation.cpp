// src/Simulation.cpp
// c++20 / Simulation physics and pixel rendering / standard library / macOS & Windows

#include "Simulation.hpp"

#include <algorithm>

namespace {

constexpr std::uint32_t packArgb(std::uint8_t r, std::uint8_t g, std::uint8_t b) {
    return 0xFF000000u | (static_cast<std::uint32_t>(r) << 16) |
           (static_cast<std::uint32_t>(g) << 8) | static_cast<std::uint32_t>(b);
}

constexpr std::uint32_t kBackgroundColor = packArgb(20, 24, 33);

}  // namespace

Simulation::Simulation(int width, int height)
    : width_(std::max(1, width)),
      height_(std::max(1, height)),
      grid_(static_cast<std::size_t>(width_ * height_)),
      rng_(std::random_device{}()) {}

bool Simulation::inBounds(int x, int y) const {
    return x >= 0 && x < width_ && y >= 0 && y < height_;
}

int Simulation::index(int x, int y) const {
    return y * width_ + x;
}

std::uint8_t Simulation::randomShade() {
    std::uniform_int_distribution<int> dist(0, 255);
    return static_cast<std::uint8_t>(dist(rng_));
}

void Simulation::clear() {
    for (Cell& cell : grid_) {
        cell = Cell{};
    }
}

void Simulation::paintCircle(int centerX, int centerY, int radius, Material material) {
    if (radius < 1) {
        radius = 1;
    }

    const int rSq = radius * radius;
    std::uniform_int_distribution<int> sprinkle(0, 5);

    for (int y = centerY - radius; y <= centerY + radius; ++y) {
        for (int x = centerX - radius; x <= centerX + radius; ++x) {
            if (!inBounds(x, y)) {
                continue;
            }
            const int dx = x - centerX;
            const int dy = y - centerY;
            if (dx * dx + dy * dy > rSq) {
                continue;
            }

            Cell& target = grid_[index(x, y)];
            if (material == Material::Empty) {
                target = Cell{};
            } else if (material == Material::Stone) {
                target.type = Material::Stone;
                target.shade = randomShade();
            } else if (target.type == Material::Empty && sprinkle(rng_) == 0) {
                target.type = material;
                target.shade = randomShade();
            }
        }
    }
}

void Simulation::moveCell(int fromX, int fromY, int toX, int toY) {
    Cell& src = grid_[index(fromX, fromY)];
    Cell& dst = grid_[index(toX, toY)];
    std::swap(src, dst);
    src.updated = true;
    dst.updated = true;
}

void Simulation::updateSand(int x, int y) {
    auto canDisplace = [this](int tx, int ty) {
        if (!inBounds(tx, ty)) {
            return false;
        }
        Material m = grid_[index(tx, ty)].type;
        return m == Material::Empty || m == Material::Water;
    };

    if (canDisplace(x, y + 1)) {
        moveCell(x, y, x, y + 1);
        return;
    }

    const int dir = (rng_() & 1u) ? 1 : -1;
    if (canDisplace(x + dir, y + 1)) {
        moveCell(x, y, x + dir, y + 1);
    } else if (canDisplace(x - dir, y + 1)) {
        moveCell(x, y, x - dir, y + 1);
    }
}

void Simulation::updateWater(int x, int y) {
    auto isEmpty = [this](int tx, int ty) {
        return inBounds(tx, ty) && grid_[index(tx, ty)].type == Material::Empty;
    };

    if (isEmpty(x, y + 1)) {
        moveCell(x, y, x, y + 1);
        return;
    }

    const int dir = (rng_() & 1u) ? 1 : -1;
    if (isEmpty(x + dir, y + 1)) {
        moveCell(x, y, x + dir, y + 1);
        return;
    }
    if (isEmpty(x - dir, y + 1)) {
        moveCell(x, y, x - dir, y + 1);
        return;
    }

    if (isEmpty(x + dir, y)) {
        moveCell(x, y, x + dir, y);
    } else if (isEmpty(x - dir, y)) {
        moveCell(x, y, x - dir, y);
    }
}

void Simulation::step() {
    for (Cell& cell : grid_) {
        cell.updated = false;
    }

    for (int y = height_ - 1; y >= 0; --y) {
        for (int i = 0; i < width_; ++i) {
            const int x = scanLeftToRight_ ? i : (width_ - 1 - i);
            Cell& cell = grid_[index(x, y)];
            if (cell.updated) {
                continue;
            }

            if (cell.type == Material::Sand) {
                updateSand(x, y);
            } else if (cell.type == Material::Water) {
                updateWater(x, y);
            }
        }
    }

    scanLeftToRight_ = !scanLeftToRight_;
}

void Simulation::renderPixels(std::vector<std::uint32_t>& outPixels) const {
    outPixels.resize(static_cast<std::size_t>(width_ * height_));

    for (int i = 0; i < width_ * height_; ++i) {
        const Cell& cell = grid_[i];
        switch (cell.type) {
            case Material::Empty:
                outPixels[i] = kBackgroundColor;
                break;
            case Material::Sand: {
                const std::uint8_t s = cell.shade;
                outPixels[i] = packArgb(
                    static_cast<std::uint8_t>(212 + (s % 38)),
                    static_cast<std::uint8_t>(168 + (s % 40)),
                    static_cast<std::uint8_t>(92 + (s % 30)));
                break;
            }
            case Material::Water: {
                const std::uint8_t s = cell.shade;
                outPixels[i] = packArgb(
                    static_cast<std::uint8_t>(45 + (s % 20)),
                    static_cast<std::uint8_t>(128 + (s % 35)),
                    static_cast<std::uint8_t>(210 + (s % 40)));
                break;
            }
            case Material::Stone: {
                const std::uint8_t s = cell.shade;
                const std::uint8_t v = static_cast<std::uint8_t>(96 + (s % 34));
                outPixels[i] = packArgb(v, static_cast<std::uint8_t>(v + 3), static_cast<std::uint8_t>(v + 8));
                break;
            }
        }
    }
}
