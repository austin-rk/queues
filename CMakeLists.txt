cmake_minimum_required(VERSION 3.10)
project(ConcurrentQueueExperiments)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED True)

find_package(Threads REQUIRED)

add_executable(bounded_queue boundedQueue.cpp)
target_link_libraries(bounded_queue Threads::Threads)

add_executable(unbounded_queue unboundedQueue.cpp)
target_link_libraries(unbounded_queue Threads::Threads)