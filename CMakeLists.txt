cmake_minimum_required(VERSION 4.1)
project(Myrmidon)

set(CMAKE_CXX_STANDARD 26)

if (NOT CMAKE_BUILD_TYPE)
set(CMAKE_BUILD_TYPE Release)
endif()

add_subdirectory(src)

add_executable(Myrmidon main.cpp)
target_link_libraries(Myrmidon PRIVATE myrmidon_engine)

enable_testing()
add_subdirectory(tests)
