CXX ?= g++
CXXFLAGS ?= -std=c++14 -Wall -Wextra -pedantic

.PHONY: all test clean

all: bin/digital_clock bin/test_alarm

bin:
	mkdir -p bin

bin/digital_clock: src/digital_clock.cpp | bin
	$(CXX) $(CXXFLAGS) src/digital_clock.cpp -o bin/digital_clock

bin/test_alarm: tests/test_alarm.cpp src/digital_clock.cpp | bin
	$(CXX) $(CXXFLAGS) tests/test_alarm.cpp -o bin/test_alarm

test: bin/test_alarm
	./bin/test_alarm

clean:
	rm -rf bin

