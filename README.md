# The Solar System (Układ Słoneczny) - OpenGL

Prosta trójwymiarowa symulacja Układu Słonecznego napisana w C++ z wykorzystaniem biblioteki OpenGL. Projekt powstał w ramach ćwiczeń z grafiki komputerowej.

## Funkcjonalności

*   **Trójwymiarowe modele** reprezentujące planety oraz słońce.
*   **Rysowanie orbit** (`Orbit.cpp`) uwidaczniające ścieżki poruszania się ciał niebieskich.
*   **Hierarchia obiektów grafu sceny** (Scene Graph) - obiekty powiązane są za pomocą struktury węzłów (`Node.cpp`).
*   **Interfejs graficzny (GUI)** zaimplementowany w oparciu o bibliotekę **ImGui**, umożliwiający sterowanie m.in. kamerą oraz zachowaniem symulacji.

## Technologie

Projekt wykorzystuje nowoczesne narzędzia i podejście programistyczne:
*   **Język programowania:** C++
*   **API Graficzne:** OpenGL
*   **Zależności i biblioteki:** ImGui do obsługi interfejsu (dostępne w `thirdparty`)
*   **System budowania projeków:** CMake

## Wymagania wstępne

Zanim zaczniesz budować projekt, przygotuj:
1. Środowisko programistyczne kompatybilne z C++ (Visual Studio 2019/2022, CLion, itd.).
2. Zainstalowany system budowania programów **CMake** (dodany do zmiennej środowiskowej PATH).
3. _Użytkownicy Windows 10/11:_ Włączony **Tryb programisty (Developer Mode)**.

## Budowanie i kompilacja projektu

W głównym folderze projektu otwórz terminal i wykonaj poniższe polecenie:

```bash
cmake -B build
```

Alternatywnie w systemie Windows możesz uruchomić skrypt `setup_project.bat`. Spowoduje to wygenerowanie wszystkich niezbędnych plików konfiguracyjnych wewnątrz folderu `build`.

### Uruchomienie projektu:
*   **Visual Studio:** Przejdź do folderu `build`, otwórz wygenerowaną solucję (`.sln`). Następnie kliknij prawym przyciskiem myszy na główny projekt, z menu wybierz opcję _Ustaw jako projekt startowy (Set as Startup Project)_ i skompiluj aplikację.
*   **CLion:** Po prostu otwórz plik główny `CMakeLists.txt` z poziomu menedżera "Open Project". Środowisko automatycznie przeprowadzi konfigurację CMake, po czym program będzie gotowy do uruchomienia ikoną "Run".

## Wskazówki projektowe

Wszelkie zasoby graficzne (tekstury, pliki konfiguracyjne modeli) powinieneś umieszczać w folderze `res`.
Odwołując się do tekstur z poziomu kodu trzymaj się ścieżek względnych np.: `"res/textures/stone.jpg"`.
Projekt nie zawiera modeli oraz tekstur ze względu na wielkość plików.