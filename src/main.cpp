#include "Chip8.hpp"
#include "Platform.hpp"
#include <chrono>
#include <iostream>

int main(int argc, char **argv) {
  if (argc < 2) {
    std::cerr << "Usage: " << argv[0] << " <ROM Filepath>\n";
    return 1;
  }

  int VideoScale = std::stoi(argv[1]);
  int cycleDelay = std::stoi(argv[2]);
  char const *romFilename = argv[3];

  int windowWidth = SCREEN_WIDTH * VideoScale;
  int windowHeight = SCREEN_HEIGHT * VideoScale;

  Platform platform("Chip-8 Emulator", windowWidth, windowHeight, SCREEN_WIDTH,
                    SCREEN_HEIGHT);
  Chip8 chip8;

  chip8.initialize();
  chip8.LoadROM(romFilename);

  int videoPitch = sizeof(chip8.video[0]) * SCREEN_WIDTH;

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

      chip8.Cycle();

      platform.Update(chip8.video, videoPitch);
    }
  }
  return 0;
}
