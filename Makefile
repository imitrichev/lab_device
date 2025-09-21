CXX = g++

CXXFLAGS = -std=c++20 -Wall -Wextra

all:
	$(CXX) $(CXXFLAGS) device.cpp -o a.out

test: test_divider.cpp
	$(CXX) $(CXXFLAGS) test_divider.cpp -lgtest -lgtest_main -pthread -o test_divider.out
	./test_divider.out

clean:
	rm -f a.out test_divider.out