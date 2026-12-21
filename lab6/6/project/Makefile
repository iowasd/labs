CXX := g++
CXXFLAGS := -std=c++17 -Wall -Wextra -pedantic -O2 -I/usr/include/postgresql
LDLIBS := -lpq
TARGET := restaurant
SOURCES := main.cpp database.cpp

.PHONY: all demo clean

all: $(TARGET)

$(TARGET): $(SOURCES) database.h
	$(CXX) $(CXXFLAGS) $(SOURCES) -o $(TARGET) $(LDLIBS)

demo: $(TARGET)
	./$(TARGET) --demo

clean:
	rm -f $(TARGET)
