CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -pedantic -Iinclude
TARGET = library_manager
SOURCES = main.cpp src/Book.cpp src/Library.cpp
OBJECTS = main.o src/Book.o src/Library.o

.PHONY: all clean run

all: $(TARGET)

$(TARGET): $(OBJECTS)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(OBJECTS)

main.o: main.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

src/Book.o: src/Book.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

src/Library.o: src/Library.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	rm -f $(OBJECTS) $(TARGET)

run: $(TARGET)
	./$(TARGET)
