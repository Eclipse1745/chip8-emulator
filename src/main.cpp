#include "Chip8.hpp"
#include "Platform.hpp"
#include <chrono>
#include <iostream>

int main(int argc, char **argv) {
  if (argc < 4) {
    std::cerr << "Usage: " << argv[0]
              << " <video scale> <cycles per frame> <ROM Filepath>\n";
    return 1;
  }

  const int VideoScale = std::stoi(argv[1]);
  const int cyclesPerFrame = std::stoi(argv[2]);
  char const *romFilename = argv[3];

  const int cycleDelay = 1000 / 60;

  int windowWidth = SCREEN_WIDTH * VideoScale;
  int windowHeight = SCREEN_HEIGHT * VideoScale;

  Platform platform("Chip-8 Emulator", windowWidth, windowHeight, SCREEN_WIDTH,
                    SCREEN_HEIGHT);

  Sound beep = LoadSound("beep.wav");
  if (beep.stream.buffer == NULL) {
    std::cerr << "Failed to load beep.wav\n";
  }

  Chip8 chip8;
  chip8.initialize();
  chip8.LoadROM(romFilename);

  auto lastCycleTime = std::chrono::high_resolution_clock::now();
  bool quit = false;

  while (!quit) {
    quit = platform.ProcessInput(chip8.keypad);

    auto currentTime = std::chrono::high_resolution_clock::now();
    float dt = std::chrono::duration<float, std::chrono::milliseconds::period>(
                   currentTime - lastCycleTime)
                   .count();

    if (dt > cycleDelay) {
      lastCycleTime = currentTime;

      for (int i = 0; i < cyclesPerFrame; i++) {
        chip8.Cycle();
      }

      chip8.TickTimers();
      if (chip8.soundTimer > 0) {
        if (!IsSoundPlaying(beep)) {
          PlaySound(beep);
        }
      }
      platform.Update(chip8.video);
    }
  }
  UnloadSound(beep);
  return 0;
}
