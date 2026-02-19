# 🏈 Spartan Touchdown

![C++](https://img.shields.io/badge/C++-17-blue.svg)
![Framework](https://img.shields.io/badge/Framework-wxWidgets-green.svg)
![Build](https://img.shields.io/badge/Build-CMake-orange.svg)
![Tests](https://img.shields.io/badge/Tests-GoogleTest-red.svg)

**Spartan Touchdown** is a high-octane, side-scrolling platformer game built with C++ and wxWidgets. Take control of the Spartan football and navigate through challenging levels filled with obstacles, enemies, and collectible coins to reach the ultimate goalpost!

---

## ✨ Features

- **Dynamic Gameplay**: Physics-based movement including gravity, jumping, and momentum.
- **Classic Enemies**: Face off against iconic foes like **Bowser** and dodge his lethal fireballs.
- **Multiple Levels**: Four distinct levels (0-3) with increasing difficulty and unique environments (Grass, Snow, Lava).
- **Collectibles**: Grab coins to boost your score while racing against the clock.
- **Polish & Animation**: Features "Level Begin" overlays, smooth camera scrolling, and a special "Congratulations" animation for champions.
- **Robust Testing**: Over 40+ unit tests covering collision detection, scoring, and game logic.

---

## 🚀 Getting Started

### Prerequisites

You will need the following installed on your system:
- **CMake** (3.24 or higher)
- **wxWidgets** (3.2 or higher)
- A C++17 compatible compiler (Clang/GCC/MSVC)

### Build Instructions

1.  **Clone the repository**:
    ```bash
    git clone https://github.com/niharika-kanw/SpartanTouchdown.git
    cd SpartanTouchdown
    ```

2.  **Generate build files and compile**:
    ```bash
    mkdir build && cd build
    cmake ..
    make -j$(sysctl -n hw.ncpu)
    ```

3.  **Run the Game**:
    ```bash
    ./SpartanTouchdown.app/Contents/MacOS/SpartanTouchdown
    ```

### Running Tests

To verify the game logic and ensure everything is running correctly:
```bash
./Tests/Tests_run
```

---

## 🎮 How to Play

| Key | Action |
| :--- | :--- |
| **Space** | Jump |
| **Right Arrow** | Move Forward (Scroll Right) |
| **Left Arrow** | Move Backward (Scroll Left) |
| **Levels Menu** | Manually switch between Levels 0-3 |

---

## 🛠 Tech Stack

- **Language**: C++17
- **UI Framework**: [wxWidgets](https://www.wxwidgets.org/)
- **Build System**: [CMake](https://cmake.org/)
- **Testing**: [GoogleTest (gtest)](https://github.com/google/googletest)
- **Data**: XML-based level loading for easy map creation.

---

## 👨‍💻 Contributors

Developed with ❤️ by the Spartan Touchdown team.

---

*Go Green! Go White!* 🌲⚪️
