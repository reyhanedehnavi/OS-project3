CXX = g++
CXXFLAGS = -std=c++20 -Wall -Wextra -O2 -pthread
SRC = main.cpp counter.cpp config.cpp input.cpp judge.cpp output.cpp
HDR = counter.h config.h input.h logger.h bounded_queue.h resource_manager.h slot_pool.h scoreboard.h judge.h output.h

minijudge: $(SRC) $(HDR)
	$(CXX) $(CXXFLAGS) $(SRC) -o minijudge

clean:
	rm -f minijudge
