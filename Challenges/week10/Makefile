CXX = g++
CXXFLAGS = -std=c++20 -Wall -Wextra

PROGS = challenge10_1 challenge10_2 challenge10_3 challenge10_4

all: $(PROGS)

%: %.cpp
	$(CXX) $(CXXFLAGS) -o $@ $<

clean:
	rm -f $(PROGS)

.PHONY: all clean
