# CHIP-8 Emulator

A CHIP-8 emulator written in C++ using [raylib](https://www.raylib.com/) for rendering.

Built by following the tutorial by Austin Morlan:
**https://austinmorlan.com/posts/chip8_emulator/**

## Dependencies

- g++ (C++17)
- [raylib](https://github.com/raysan5/raylib)

## Build

```bash
make
```

## Usage

```bash
./main <scale> <cycles per frame> <rom>
```

| Argument | Description |
|---|---|
| `scale` | Window scale factor (e.g. `10` = 640x320) |
| `cycles_per_frame` | Number of CPU cycles to run per frame (e.g. `12`)|
| `rom` | Path to a `.ch8` ROM file |

**Example:**
```bash
./main 10 12 'Tetris.ch8'
```

## Keypad

CHIP-8's 16-key hex keypad maps to:

```
CHIP-8    Keyboard
1 2 3 C   1 2 3 4
4 5 6 D   Q W E R
7 8 9 E   A S D F
A 0 B F   Z X C V
```
