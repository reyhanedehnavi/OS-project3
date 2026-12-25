CXX = g++
CXXFLAGS = -std=c++20 -Wall -Wextra -O2 -pthread
SRC = main.cpp counter.cpp config.cpp input.cpp judge.cpp
HDR = counter.h config.h input.h logger.h bounded_queue.h slot_pool.h judge.h

minijudge: $(SRC) $(HDR)
	$(CXX) $(CXXFLAGS) $(SRC) -o minijudge

clean:
	rm -f minijudge
