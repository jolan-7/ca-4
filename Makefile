# Music Player - Terminal TUI (C++ / miniaudio)
# Build from the CA4 project root:
#   mingw32-make
#   mingw32-make run
#   mingw32-make clean
#
# Requires MSYS2 MinGW g++ in PATH.

CXX      := g++
CXXFLAGS := -std=c++17 -Wall -Wextra -O2 -Isrc
LDFLAGS  := -lwinmm -lole32

SRC_DIR   := src
BUILD_DIR := build
TARGET    := music_player.exe

SOURCES := $(wildcard $(SRC_DIR)/*.cpp)
OBJECTS := $(patsubst $(SRC_DIR)/%.cpp,$(BUILD_DIR)/%.o,$(SOURCES))

# Uncomment for debug builds: mingw32-make DEBUG=1
ifdef DEBUG
CXXFLAGS := -std=c++17 -Wall -Wextra -g -O0 -Isrc
endif

.PHONY: all clean run rebuild

all: $(BUILD_DIR) $(TARGET)

$(BUILD_DIR):
	@if not exist "$(BUILD_DIR)" mkdir "$(BUILD_DIR)"

$(TARGET): $(OBJECTS)
	$(CXX) $(OBJECTS) -o $@ $(LDFLAGS)

$(BUILD_DIR)/%.o: $(SRC_DIR)/%.cpp | $(BUILD_DIR)
	$(CXX) $(CXXFLAGS) -c $< -o $@

run: $(TARGET)
	./$(TARGET)

rebuild: clean all

clean:
ifeq ($(OS),Windows_NT)
	-if exist $(BUILD_DIR) rmdir /s /q $(BUILD_DIR)
	-if exist $(TARGET) del /q $(TARGET)
else
	rm -rf $(BUILD_DIR) $(TARGET)
endif
