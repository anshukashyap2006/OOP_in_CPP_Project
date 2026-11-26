CXX := g++
CXXFLAGS := -std=c++17 -Wall -Wextra -pedantic -static -Iinclude

TARGET := build/erl_hub.exe
SRCS := $(wildcard src/*.cpp)
OBJS := $(patsubst src/%.cpp,build/%.o,$(SRCS))

all: $(TARGET)

$(TARGET): $(OBJS)
	@if not exist build mkdir build
	$(CXX) $(CXXFLAGS) -o $@ $^

build/%.o: src/%.cpp
	@if not exist build mkdir build
	$(CXX) $(CXXFLAGS) -c $< -o $@

run: $(TARGET)
	./$(TARGET)

clean:
	@if exist build rmdir /s /q build

.PHONY: all run clean
