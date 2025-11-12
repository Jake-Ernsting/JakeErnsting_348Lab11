CXX      := g++
CXXFLAGS := -std=gnu++17 -O2 -Wall -Wextra -pedantic
TARGET   := matrix_app

all: $(TARGET)

$(TARGET): main.cpp
	$(CXX) $(CXXFLAGS) $< -o $@

run: $(TARGET)
	./$(TARGET) sample.txt

clean:
	rm -f $(TARGET)
