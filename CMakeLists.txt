cmake_minimum_required(VERSION 3.10)
project(ConcurrentLogAnalyzer)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
add_executable(LogAnalyzer main.cpp AnalysisEngine.cpp)
# Required for std::thread
find_package(Threads REQUIRED)
target_link_libraries(LogAnalyzer PRIVATE Threads::Threads)
