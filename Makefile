CXX = g++
CXXFLAGS = -std=c++20 -Wall -Wextra -O2 -pthread
SRC = main.cpp counter.cpp
HDR = counter.h

minijudge: $(SRC) $(HDR)
	$(CXX) $(CXXFLAGS) $(SRC) -o minijudge

clean:
	rm -f minijudge
