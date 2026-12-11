# Makefile
# make / project build / clang++ & sdl2-config / macOS & Linux

CXX := clang++
CXXFLAGS := -std=c++20 -O2 -Wall -Wextra
SDL_CFLAGS := $(shell sdl2-config --cflags)
SDL_LIBS := $(shell sdl2-config --libs)

TARGET := piaskownica
SRCS := src/main.cpp src/Simulation.cpp

all: $(TARGET)

$(TARGET): $(SRCS) src/Simulation.hpp
	$(CXX) $(CXXFLAGS) $(SDL_CFLAGS) $(SRCS) -o $(TARGET) $(SDL_LIBS)

clean:
	rm -f $(TARGET)

.PHONY: all clean
