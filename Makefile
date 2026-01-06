CXX = clang++
SDK_PATH = $(shell xcrun --show-sdk-path 2>/dev/null || echo "/Library/Developer/CommandLineTools/SDKs/MacOSX.sdk")
# Оптимизация размера вместо скорости
CXXFLAGS = -std=c++17 -Wall -Wextra -Os -isysroot $(SDK_PATH) -I$(SDK_PATH)/usr/include/c++/v1
LDFLAGS = -Wl,-dead_strip
TARGET = game_of_life
TARGET_SDL = game_of_life_sdl
SOURCES = main.cpp game_of_life.cpp
SOURCES_SDL = main_sdl.cpp game_of_life.cpp
OBJECTS = $(SOURCES:.cpp=.o)
OBJECTS_SDL = $(SOURCES_SDL:.cpp=.o)

# Проверка наличия SDL2
SDL2_PREFIX = $(shell brew --prefix sdl2 2>/dev/null || echo "/opt/homebrew/opt/sdl2")
SDL2_CFLAGS = $(shell pkg-config --cflags sdl2 2>/dev/null || $(SDL2_PREFIX)/bin/sdl2-config --cflags 2>/dev/null || echo "-I$(SDL2_PREFIX)/include")
SDL2_LIBS = $(shell pkg-config --libs sdl2 2>/dev/null || $(SDL2_PREFIX)/bin/sdl2-config --libs 2>/dev/null || echo "-L$(SDL2_PREFIX)/lib -lSDL2")

.PHONY: all clean run run-sdl sdl

all: $(TARGET)

sdl: $(TARGET_SDL)

$(TARGET): $(OBJECTS)
	$(CXX) $(CXXFLAGS) $(LDFLAGS) -o $(TARGET) $(OBJECTS)
	strip -x $(TARGET)

$(TARGET_SDL): $(OBJECTS_SDL)
	$(CXX) $(CXXFLAGS) $(LDFLAGS) $(SDL2_LIBS) -o $(TARGET_SDL) $(OBJECTS_SDL)
	strip -x $(TARGET_SDL)

%.o: %.cpp game_of_life.h
	$(CXX) $(CXXFLAGS) $(SDL2_CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJECTS) $(OBJECTS_SDL) $(TARGET) $(TARGET_SDL)

run: $(TARGET)
	./$(TARGET)

run-sdl: $(TARGET_SDL)
	./$(TARGET_SDL)

