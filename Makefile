#348 Lab 10 Makefile

CXX = g++
CXXFLAGS = -std=c++11 -Wall
TARGET = 348_lab10
SRC = 348_lab10.cpp

all: $(TARGET)

$(TARGET): $(SRC)
	$(CXX) $(CXXFLAGS) $(SRC) -o $(TARGET)

clean:
	rm -f $(TARGET)
