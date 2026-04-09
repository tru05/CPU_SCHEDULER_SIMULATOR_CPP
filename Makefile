CXX      = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -O2
TARGET   = scheduler

all: $(TARGET)

$(TARGET): scheduler.cpp
	$(CXX) $(CXXFLAGS) -o $(TARGET) scheduler.cpp

clean:
	rm -f $(TARGET)
