# Entropy

A small Tetris-inspired project made entirely from scratch in C++ using SDL3.

## About

Entropy is a small personal project developed as a minimalistic desktop idle app.

The game features a grid-based system where blocks fall and move randomly across the board. When a row is completely filled, it gets cleared and the rows above it move down.

The main goal of this project was to Code something from scratch without any AI assistance whatsoever (except this README because I do not care about them and neither do others).

## Features

- Grid-based game system.
- Random horizontal block movement.
- Automatic block placement.
- Row detection and clearing.
- Real-time elapsed time counter.
- SDL3 rendering.

## Built With

- **C++** – Main programming language.
- **SDL3** – Graphics, window management and input handling.
- **SDL3_ttf** – Text rendering.
- MyFirstEngine classes (see my repos for info)

## Project Structure

The project uses custom classes to organize its functionality:

- `Tile` – Represents an individual grid cell.
- `Grid` – Manages the game board and row clearing.
- `Block` – Handles block movement and placement.
- `Tempo` – Tracks and displays elapsed time.


Also you will need to build the app using the repo's CMake File. I may add the executable in Itch.io in the future.


## IMAGE
<img width="400" height="480" alt="image" src="https://github.com/user-attachments/assets/9fed668d-cb68-4f28-847a-fbdf4cf3b9d9" />
