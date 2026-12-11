# Piaskownica 2D

Symulacja automatów komórkowych (spadający piasek, woda i kamień) napisana w C++20 z wykorzystaniem biblioteki SDL2.

## Sterowanie

- **Lewy przycisk myszy** – rysowanie wybranym materiałem
- **Prawy przycisk myszy** – gumka (usuwanie komórek)
- **1 / 2 / 3** – wybór materiału: `1` Piasek, `2` Woda, `3` Kamień
- **Kółko myszy** lub **`[` / `]`** – zmiana rozmiaru pędzla (`2`–`24`)
- **Spacja** – pauza / wznowienie symulacji
- **C** – wyczyszczenie całej planszy
- **Esc** – zamknięcie programu

Aktualny materiał, rozmiar pędzla oraz stan pauzy są wyświetlane na pasku tytułu okna.

## Budowa projektu

- `src/Simulation.hpp`, `src/Simulation.cpp` – logika siatki `400x300` (klasa `Simulation`), typy materiałów (`Material::Empty`, `Sand`, `Water`, `Stone`) oraz generowanie bufora pikseli `ARGB8888`.
- `src/main.cpp` – inicjalizacja SDL2 (z automatycznym zwalnianiem zasobów w strukturze `SdlApp`), obsługa wejścia i pętla renderująca skalująca siatkę `2x` do okna `800x600`.

### Jak działa symulacja

1. Każda komórka przechowuje swój typ (`Material`), losowy odcień (`shade`) z generatora `std::mt19937` oraz flagę `updated`, która zapobiega wielokrotnemu przesunięciu tej samej cząsteczki w jednej klatce.
2. W metodzie `Simulation::step()` siatka jest przeglądana od dołu do góry, a kierunek poziomy (`scanLeftToRight_`) zmienia się w co drugim kroku, żeby stosy piasku układały się symetrycznie.
3. **Piasek** spada pionowo lub po skosie i potrafi wypierać wodę (tonie w niej).
4. **Woda** spada w dół, zsuwa się po skosie, a gdy napotka przeszkodę, rozlewa się na boki.
5. **Kamień** tworzy nieruchome przeszkody i ściany.

## Kompilacja

### macOS (Homebrew SDL2)

```bash
clang++ -std=c++20 -O2 src/main.cpp src/Simulation.cpp -o piaskownica $(sdl2-config --cflags --libs)
```

lub przez `make`:

```bash
make
```
