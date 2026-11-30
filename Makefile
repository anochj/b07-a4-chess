CXX = c++
CPPFLAGS += -I.
CXXFLAGS = -std=c++20 -Wall -Wextra -Wpedantic -O2

SOURCES := main.cc $(wildcard core/*.cc board/*.cc pieces/*.cc player/*.cc commands/*.cc)
OBJECTS := $(SOURCES:.cc=.o)
DEPS := $(OBJECTS:.o=.d) test_moves.d

.PHONY: all test clean

all: chess

chess: $(OBJECTS)
	$(CXX) $(LDFLAGS) $^ $(LDLIBS) -o $@

test_moves: $(filter-out main.o,$(OBJECTS)) test_moves.o
	$(CXX) $(LDFLAGS) $^ $(LDLIBS) -o $@

test: test_moves
	./test_moves

%.o: %.cc
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -MMD -MP -c $< -o $@

clean:
	rm -f $(OBJECTS) $(DEPS) test_moves.o chess test_moves

-include $(DEPS)
