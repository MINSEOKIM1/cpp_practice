CC = g++
CFLAGS = -Wall -Wextra -std=c++20 -O2 -MMD -MP -pthread
SRC = $(wildcard src/*.cpp)
OBJ = $(SRC:src/%.cpp=build/%.o)
TARGET = result

all: $(TARGET)

$(TARGET): $(OBJ)
	$(CC) $(CFLAGS) -o $@ $^

build/%.o: src/%.cpp
	$(CC) $(CFLAGS) -Iinclude -c $< -o $@

-include $(OBJ:.o=.d)

clean:
	rm -f $(OBJ) $(TARGET)
