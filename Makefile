# Compiler and Flags
CXX = g++
CXXFLAGS = -O3 -std=c++17 -Wall -Wextra
LDFLAGS = -pthread

# Targets
TARGETS = qmr_bench qmr_mt

all: $(TARGETS)

qmr_bench: qmr_benchmark.cpp
	$(CXX) $(CXXFLAGS) qmr_benchmark.cpp -o qmr_bench

qmr_mt: qmr_multithread.cpp
	$(CXX) $(CXXFLAGS) $(LDFLAGS) qmr_multithread.cpp -o qmr_mt

clean:
	rm -f $(TARGETS)
