CXX = g++
CXXFLAGS = -Wall -Wextra -std=c++17

TARGET = llisttest2
OBJS = llisttest2.o linkedlist.o

$(TARGET): $(OBJS)
	$(CXX) $(CXXFLAGS) -o $@ $^

llisttest2.o: llisttest2.cpp linkedlist.h node.h
	$(CXX) $(CXXFLAGS) -c $<

linkedlist.o: linkedlist.cpp linkedlist.h node.h
	$(CXX) $(CXXFLAGS) -c $<

clean:
	rm -f $(TARGET) $(OBJS)

.PHONY: clean
