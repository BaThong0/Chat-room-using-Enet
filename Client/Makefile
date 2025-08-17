# Compiler and flags
CXX = g++
CXXFLAGS = -g -O0 -fpermissive -Wall
LDFLAGS = -lenet -lpthread -lncurses

# If ENet is in a custom location, uncomment and adjust:
# CXXFLAGS += -I/home/user/enet/include
# LDFLAGS += -L/home/user/enet/lib

# Source files
SRCS = main.cpp chat_screen.cpp
OBJS = $(SRCS:.cpp=.o)

# Output binary
TARGET = my_program

# Default target
all: $(TARGET)

# Linking
$(TARGET): $(OBJS)
	$(CXX) $(CXXFLAGS) -o $@ $(OBJS) $(LDFLAGS)

# Compiling
%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

# Clean build files
clean:
	rm -f $(OBJS) $(TARGET)

# Run program
run: $(TARGET)
	./$(TARGET)
