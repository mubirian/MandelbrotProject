CXX = g++
CXXFLAGS = -std=c++17 -Wall -O2 -pthread
LIBS = -lsfml-graphics -lsfml-window -lsfml-system -pthread

SRCS = main.cpp ComplexPlane.cpp
OBJS = $(SRCS:.cpp=.o)
TARGET = mandelbrot

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CXX) $(OBJS) -o $(TARGET) $(LIBS)

%.o: %.cpp ComplexPlane.h
	$(CXX) $(CXXFLAGS) -c $< -o $@

run: all
	./$(TARGET)

clean:
	rm -f $(OBJS) $(TARGET)

.PHONY: all run clean
