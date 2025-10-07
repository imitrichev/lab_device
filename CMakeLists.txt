cmake_minimum_required(VERSION 3.10)
project(ReactorProject)

set(CMAKE_CXX_STANDARD 14)

include_directories(include)

add_executable(reactor_demo src/main.cpp src/Reactor.cpp)
add_executable(reactor_tests tests/test_reactor.cpp src/Reactor.cpp)