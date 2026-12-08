CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -O2

all: memeye

memeye: main.cpp paging_core.h optimal_algo.h contiguous_alloc.h
	$(CXX) $(CXXFLAGS) main.cpp -o memeye

clean:
	rm -f memeye