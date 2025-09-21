all:
	$(CXX) $(CXXFLAGS) device.cpp -o a.out

test_divider: test_divider.cpp device.cpp
	$(CXX) $(CXXFLAGS) test_divider.cpp device.cpp -lgtest -lgtest_main -pthread -o test_divider.out
	./test_divider.out

program_with_tests: device.cpp test_divider.cpp
	$(CXX) $(CXXFLAGS) device.cpp test_divider.cpp -lgtest -lgtest_main -pthread -o program_with_tests.out
	./program_with_tests.out