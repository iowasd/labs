CXX := g++
CXXFLAGS := -std=c++20 -O2 -Wall -Wextra -pedantic -pthread
BIN := bin

.PHONY: all test clean
all: $(BIN)/race $(BIN)/users $(BIN)/readers_writers

$(BIN):
	mkdir -p $(BIN)

$(BIN)/race: src/race.cpp | $(BIN)
	$(CXX) $(CXXFLAGS) $< -o $@

$(BIN)/users: src/users.cpp | $(BIN)
	$(CXX) $(CXXFLAGS) $< -o $@

$(BIN)/readers_writers: src/readers_writers.cpp | $(BIN)
	$(CXX) $(CXXFLAGS) $< -o $@

test: all
	$(BIN)/race 4 1000 3
	$(BIN)/users demo
	$(BIN)/users benchmark 20000 4
	$(BIN)/readers_writers both

clean:
	rm -rf $(BIN)
