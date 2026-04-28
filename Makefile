CXX = g++
CXXFLAGS = -Wall -Wextra -std=c++17 -I./raylib_include
LDFLAGS = -L./raylib_lib -lraylib -lgdi32 -lwinmm

TARGET = maze.exe
SOURCES = main.cpp maze.cpp

all: $(TARGET)

$(TARGET): $(SOURCES)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(SOURCES) $(LDFLAGS)

clean:
	rm -f $(TARGET)

run: $(TARGET)
	./$(TARGET)

.PHONY: all clean run
