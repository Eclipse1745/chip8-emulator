CXX      := g++
CXXFLAGS := -std=c++17 -Wall -Wextra -O2 -Isrc
LDFLAGS  := -lraylib -lGL -lm -lpthread -ldl -lrt -lX11

.PHONY: all clean

all:
	$(CXX) $(CXXFLAGS) src/main.cpp src/Chip8.cpp src/Platform.cpp -o main $(LDFLAGS)

clean:
	rm -f main
