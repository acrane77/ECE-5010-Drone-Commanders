# Drone Commanders — A Programmable Space Game

A space sandbox built in Godot v4.5.1 (C#) where you write real code to control your drones. Mine asteroids, engage enemies, and explore the galaxy through a custom **C-like scripting language** with its own interpreter written in C++.
> [Aaron Crane](https://github.com/acrane77), [Eli Paulin](https://github.com/EliMPaulin) & [Evan Menchion](https://github.com/EvanMenchion)
---

## Overview

Instead of clicking buttons to control drones, you write scripts. A built-in interpreter compiles and runs your code in real time, giving your drones behaviors like autonomous mining, combat AI, and sensor-driven navigation.

The interpreter is a full pipeline: lexer → parser → AST → tree-walk interpreter, compiled as a native shared library and called from Godot via GDNative/P/Invoke.

---

## Features

- **Custom scripting language** — C-like syntax with structs, loops, functions, and a full standard library of drone API calls
- **Live interpreter** — write, load, and run drone scripts without restarting the game
- **Upgrade system** — spend resources to improve drone speed, cargo capacity, weapons, and sensors
- **Inventory & trading** — collect resources through mining and programming to spend at space stations
- **Minimap & HUD** — real-time tactical overview
- **Asteroid belts, planets, and orbiting bodies** — procedurally placed systems

---

## Scripting Language

Drone scripts are written in a custom C-like language.

```c
// Example: autonomous mining drone
float scan_timer = 0.0;

void tick(float delta) {
    PowerState p = get_power();

    // Return to station when battery is low
    if (p.battery < 20.0) {
        move(station_x, station_y);
        return;
    }

    // Throttle scanning to save battery
    scan_timer += delta;
    if (scan_timer < 3.0) return;
    scan_timer = 0.0;

    // Scan and mine nearby asteroids
    int count;
    ScanResult* results = scan(400.0, &count);
    for (int i = 0; i < count; i++) {
        if (results[i].type == "Asteroid") {
            move(results[i].x, results[i].y);
            mine(i);
            return;
        }
    }
}
```

### Available API

| Function | Description |
|---|---|
| `scan(radius, &count)` | Scan for nearby objects |
| `move(x, y)` | Move to world coordinates |
| `follow(target_id)` | Track and follow a target |
| `mine(target_id)` | Mine a resource node |
| `fire_cannon(target_id)` | Fire cannon at target |
| `fire_missile(x, y)` | Fire missile at coordinates |
| `drop_cargo(slot, amount)` | Drop cargo at a space station |
| `get_power()` | Returns `PowerState` (battery, etc.) |
| `cargo(&count)` | Returns inventory as `CargoSlot[]` |
| `is_moving()` | Check if drone is in motion |
| `is_following()` | Check if drone is tracking a target |
| `stop()` | Halt all movement |
| `printf(fmt, ...)` | Debug output to console |

---

## Building the Interpreter

The interpreter must be compiled before running the game.

### Windows
```bash
cd interpreter
g++ -shared -o c_interpreter.dll api.cpp lexer.cpp parser.cpp interpreter.cpp environment.cpp callable.cpp memory.cpp native.cpp -O3 -std=c++17
mv c_interpreter.dll ../
```

### Linux
```bash
cd interpreter
g++ -shared -fPIC -o c_interpreter.so api.cpp lexer.cpp parser.cpp interpreter.cpp environment.cpp callable.cpp memory.cpp native.cpp -O3 -std=c++17
mv c_interpreter.so ../
```

### macOS
```bash
cd interpreter
g++ -dynamiclib -fPIC -o c_interpreter.dylib api.cpp lexer.cpp parser.cpp interpreter.cpp environment.cpp callable.cpp memory.cpp native.cpp -O3 -std=c++17
mv c_interpreter.dylib ../
```

---

## Getting Started

1. Clone the repository
2. Build the interpreter for your platform (see above)
3. Open the project in Godot v4.5.1
4. Run one of the demo scenes in `Demo/`:
   - `Demo_Combat.tscn` — fighter drone showcase
   - `Demo_Mining.tscn` — mining drone showcase
   - `Demo_Scan.tscn` — sensor/scan showcase
5. Load a script from `Demo/demo.txt` or write your own

---

## Project Structure

```
├── Demo/               # Demo scenes and starter scripts
├── Scenes/             # All Godot scene files (.tscn)
├── Scripts/            # C# game logic (Drone, Player, Enemy, etc.)
├── Sprites/            # Game art assets
├── interpreter/        # C++ interpreter source
│   ├── lexer.cpp/hpp
│   ├── parser.cpp/hpp
│   ├── interpreter.cpp/hpp
│   ├── environment.cpp/hpp
│   ├── callable.cpp/hpp
│   ├── memory.cpp/hpp
│   ├── native.cpp/hpp
│   └── api.cpp/hpp     # Public API exposed to Godot
└── ui/                 # HUD, inventory, upgrade panel assets
```
