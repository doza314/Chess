CXX := clang++
CXXFLAGS := -std=c++17 -Wall -Wextra -Wpedantic

INCLUDES := -Iinclude -Iexternal/include
LIBDIRS := -Lexternal/lib

LIBS := -lsfml-graphics -lsfml-window -lsfml-system

SRC := src/chess.cpp src/button.cpp src/game.cpp src/menu.cpp src/piece.cpp
BIN := bin/chess

all: $(BIN)

$(BIN): $(SRC)
	$(CXX) $(CXXFLAGS) $(SRC) $(INCLUDES) $(LIBDIRS) $(LIBS) \
		-Wl,-rpath,@executable_path/../external/lib \
		-o $(BIN)

clean:
	rm -f $(BIN)
