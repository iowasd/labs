CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -Wpedantic -Wshadow -Iinclude
TARGET = predator_prey
SRC = $(wildcard src/*.cpp)
OBJ = $(SRC:src/%.cpp=build/%.o)

all: $(TARGET)

$(TARGET): $(OBJ)
	$(CXX) $(CXXFLAGS) $^ -o $@

build/%.o: src/%.cpp | build
	$(CXX) $(CXXFLAGS) -c $< -o $@

build:
	mkdir -p build

test: $(TARGET)
	cd tests && bash run_tests.sh ../$(TARGET)

clean:
	rm -rf build $(TARGET)

.PHONY: all test clean