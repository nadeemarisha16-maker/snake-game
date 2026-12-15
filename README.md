# 🐍 Snake Game

A classic Snake game built using **C++20** and **Raylib 5.5**.

This project recreates the classic Snake arcade game, featuring grid-based movement, food collection, snake growth, collision detection, and score tracking.

Built as a hands-on C++ project to practice programming fundamentals and game development.

## Features

- Grid-based movement
- Keyboard controls using arrow keys
- Random food generation
- Snake growth after eating food
- Wall and self-collision detection
- Score tracking
- Game-over screen

## Technologies Used

- **C++20** – Game logic and programming
- **Raylib 5.5** – Graphics and input handling
- **CMake** – Build configuration
- **CLion** – Development environment

## Controls

| Key | Action |
|---|---|
| ↑ | Move up |
| ↓ | Move down |
| ← | Move left |
| → | Move right |

## How to Run

### Prerequisites

- C++ compiler with C++20 support
- CMake 3.20 or later
- Git

### Build Instructions

1. Clone the repository:

   ```bash
   git clone https://github.com/nadeemarisha16-maker/snake-game
   ```

2. Navigate to the project directory:

   ```bash
   cd Snake-Game
   ```

3. Configure the project:

   ```bash
   cmake -S . -B build
   ```

4. Build the project:

   ```bash
   cmake --build build
   ```

5. Run the generated executable.

*Note: CMake FetchContent downloads Raylib automatically during configuration.*

## What I Learned

Through this project, I practiced:

- Using C++ functions to organize game logic.
- Working with vectors to manage the snake's body.
- Using references to modify data across functions.
- Implementing game loops and frame-independent movement with delta time.
- Handling keyboard input and collision detection.
- Working with Raylib for basic graphics and game development.

## Future Improvements

- Add a restart option.
- Improve the game-over screen.
- Add sound effects and additional visual polish.

---

Created as a personal learning project.