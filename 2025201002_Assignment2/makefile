# Compiler
CXX = g++
CXXFLAGS = -Wall -g -Iinclude
LDFLAGS = -lreadline

# Target executable
TARGET = myshell

# Source and object files
SRC = src/main.cpp src/prompt.cpp src/builtins.cpp src/system.cpp src/runcommands.cpp src/autocomplete.cpp
OBJ = $(SRC:.cpp=.o)

# Rule to build the program
$(TARGET): $(OBJ)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(OBJ) $(LDFLAGS)

# Rule to compile .cpp -> .o
src/%.o: src/%.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

# Clean build files
clean:
	rm -f src/*.o $(TARGET)
