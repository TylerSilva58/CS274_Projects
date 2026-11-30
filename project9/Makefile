CXX = g++
CXXFLAGS = -Wall -Wextra -std=c++17

TARGET = llisttest
OBJS = llisttest.o linkedlist.o

$(TARGET): $(OBJS)
	$(CXX) $(CXXFLAGS) -o $@ $^

llisttest.o: llisttest.cpp linkedlist.h node.h
	$(CXX) $(CXXFLAGS) -c $<

linkedlist.o: linkedlist.cpp linkedlist.h node.h
	$(CXX) $(CXXFLAGS) -c $<

clean:
	rm -f $(TARGET) $(OBJS)

.PHONY: clean
