// src/main.cpp
// c++20 / SDL2 window loop and input handling / SDL2 / macOS & Windows

#include "Simulation.hpp"

#include <SDL.h>
#include <algorithm>
#include <cstdio>
#include <string>
#include <vector>

namespace {

constexpr int kGridWidth = 400;
constexpr int kGridHeight = 300;
constexpr int kCellScale = 2;
constexpr int kWindowWidth = kGridWidth * kCellScale;
constexpr int kWindowHeight = kGridHeight * kCellScale;
constexpr int kStepsPerFrame = 3;

struct SdlApp {
    SDL_Window* window = nullptr;
    SDL_Renderer* renderer = nullptr;
    SDL_Texture* texture = nullptr;
    bool initialized = false;

    ~SdlApp() {
        if (texture != nullptr) {
            SDL_DestroyTexture(texture);
        }
        if (renderer != nullptr) {
            SDL_DestroyRenderer(renderer);
        }
        if (window != nullptr) {
            SDL_DestroyWindow(window);
        }
        if (initialized) {
            SDL_Quit();
        }
    }
};

const char* materialName(Material m) {
    switch (m) {
        case Material::Sand:
            return "Piasek";
        case Material::Water:
            return "Woda";
        case Material::Stone:
            return "Kamien";
        case Material::Empty:
            return "Gumka";
    }
    return "Nieznany";
}

void updateWindowTitle(SDL_Window* window, Material activeMaterial, int brushRadius, bool paused) {
    std::string title = "Piaskownica 2D | Material: ";
    title += materialName(activeMaterial);
    title += " | Pedzel: " + std::to_string(brushRadius);
    if (paused) {
        title += " | [PAUZA]";
    }
    SDL_SetWindowTitle(window, title.c_str());
}

}  // namespace

int main(int argc, char* argv[]) {
    (void)argc;
    (void)argv;

    SdlApp app;
    if (SDL_Init(SDL_INIT_VIDEO) != 0) {
        std::fprintf(stderr, "SDL_Init error: %s\n", SDL_GetError());
        return 1;
    }
    app.initialized = true;

    app.window = SDL_CreateWindow(
        "Piaskownica 2D",
        SDL_WINDOWPOS_CENTERED,
        SDL_WINDOWPOS_CENTERED,
        kWindowWidth,
        kWindowHeight,
        SDL_WINDOW_SHOWN);
    if (app.window == nullptr) {
        std::fprintf(stderr, "SDL_CreateWindow error: %s\n", SDL_GetError());
        return 1;
    }

    app.renderer = SDL_CreateRenderer(
        app.window,
        -1,
        SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC);
    if (app.renderer == nullptr) {
        app.renderer = SDL_CreateRenderer(app.window, -1, SDL_RENDERER_SOFTWARE);
    }
    if (app.renderer == nullptr) {
        std::fprintf(stderr, "SDL_CreateRenderer error: %s\n", SDL_GetError());
        return 1;
    }

    app.texture = SDL_CreateTexture(
        app.renderer,
        SDL_PIXELFORMAT_ARGB8888,
        SDL_TEXTUREACCESS_STREAMING,
        kGridWidth,
        kGridHeight);
    if (app.texture == nullptr) {
        std::fprintf(stderr, "SDL_CreateTexture error: %s\n", SDL_GetError());
        return 1;
    }

    Simulation sim(kGridWidth, kGridHeight);
    std::vector<std::uint32_t> frameBuffer(static_cast<std::size_t>(kGridWidth * kGridHeight));

    Material activeMaterial = Material::Sand;
    int brushRadius = 10;
    bool paused = false;
    bool running = true;

    updateWindowTitle(app.window, activeMaterial, brushRadius, paused);

    while (running) {
        bool titleDirty = false;
        SDL_Event event;

        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_QUIT) {
                running = false;
            } else if (event.type == SDL_KEYDOWN && event.key.repeat == 0) {
                switch (event.key.keysym.sym) {
                    case SDLK_ESCAPE:
                        running = false;
                        break;
                    case SDLK_SPACE:
                        paused = !paused;
                        titleDirty = true;
                        break;
                    case SDLK_c:
                        sim.clear();
                        break;
                    case SDLK_1:
                        activeMaterial = Material::Sand;
                        titleDirty = true;
                        break;
                    case SDLK_2:
                        activeMaterial = Material::Water;
                        titleDirty = true;
                        break;
                    case SDLK_3:
                        activeMaterial = Material::Stone;
                        titleDirty = true;
                        break;
                    case SDLK_LEFTBRACKET:
                        brushRadius = std::max(2, brushRadius - 2);
                        titleDirty = true;
                        break;
                    case SDLK_RIGHTBRACKET:
                        brushRadius = std::min(24, brushRadius + 2);
                        titleDirty = true;
                        break;
                    default:
                        break;
                }
            } else if (event.type == SDL_MOUSEWHEEL) {
                if (event.wheel.y != 0) {
                    brushRadius = std::clamp(brushRadius + event.wheel.y * 2, 2, 24);
                    titleDirty = true;
                }
            }
        }

        if (titleDirty) {
            updateWindowTitle(app.window, activeMaterial, brushRadius, paused);
        }

        int mouseX = 0;
        int mouseY = 0;
        const Uint32 buttons = SDL_GetMouseState(&mouseX, &mouseY);
        const int gridX = mouseX / kCellScale;
        const int gridY = mouseY / kCellScale;

        if ((buttons & SDL_BUTTON(SDL_BUTTON_RIGHT)) != 0) {
            sim.paintCircle(gridX, gridY, brushRadius, Material::Empty);
        } else if ((buttons & SDL_BUTTON(SDL_BUTTON_LEFT)) != 0) {
            sim.paintCircle(gridX, gridY, brushRadius, activeMaterial);
        }

        if (!paused) {
            for (int stepIndex = 0; stepIndex < kStepsPerFrame; ++stepIndex) {
                sim.step();
            }
        }

        sim.renderPixels(frameBuffer);

        if (SDL_UpdateTexture(app.texture, nullptr, frameBuffer.data(), kGridWidth * 4) != 0) {
            std::fprintf(stderr, "SDL_UpdateTexture error: %s\n", SDL_GetError());
            return 1;
        }
        if (SDL_RenderClear(app.renderer) != 0 ||
            SDL_RenderCopy(app.renderer, app.texture, nullptr, nullptr) != 0) {
            std::fprintf(stderr, "SDL_Render error: %s\n", SDL_GetError());
            return 1;
        }
        SDL_RenderPresent(app.renderer);
    }

    return 0;
}
