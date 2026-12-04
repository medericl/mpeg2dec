CXXFLAGS = -O2 -Wall -Wextra -std=c++17 -Isrc $(shell pkg-config --cflags sdl2)
LDLIBS = $(shell pkg-config --libs sdl2)

SRC = main.cpp $(wildcard src/*.cpp)
HDR = $(wildcard src/*.hh)

player: $(SRC) $(HDR)
	g++ $(CXXFLAGS) -o player $(SRC) $(LDLIBS)

clean:
	rm -f player
