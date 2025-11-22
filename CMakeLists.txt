cmake_minimum_required(VERSION 3.30)
project(SquareRootsModP)

set(CMAKE_CXX_STANDARD 20)

find_package(TBB REQUIRED)
find_package(nlohmann_json REQUIRED)

add_executable(SquareRootsModP main.cpp
        finite_field_arithmetic.cpp
        finite_field_arithmetic.h
        sign_vectors.cpp
        sign_vectors.h
        sorting.cpp
        sorting.h
        prefix_matching.cpp
        prefix_matching.h
        output.cpp
        output.h
        degree_counting.cpp
        degree_counting.h)

target_link_libraries(SquareRootsModP PRIVATE TBB::tbb nlohmann_json::nlohmann_json)