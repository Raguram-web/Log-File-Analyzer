
CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra

TARGET = log_analyzer

SOURCES = main.cpp LogAnalyzer.cpp

all:
	$(CXX) $(CXXFLAGS) $(SOURCES) -o $(TARGET)

clean:
	rm -f $(TARGET)

