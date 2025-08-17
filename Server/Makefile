# Compiler and flags
CXX = g++
CXXFLAGS = -g -O0 -fpermissive -Wall
LDFLAGS = -lenet

# If ENet is in a custom location, uncomment and adjust:
# CXXFLAGS += -I/home/user/enet/include
# LDFLAGS += -L/home/user/enet/lib

# Output binary
TARGET = server

# Default target
all: $(TARGET)

# Build the server from main.cpp
$(TARGET): main.cpp
	$(CXX) $(CXXFLAGS) -o $@ main.cpp $(LDFLAGS)

# Clean build files
clean:
	rm -f $(TARGET)

# Run program
run: $(TARGET)
	./$(TARGET)
