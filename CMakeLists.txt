cmake_minimum_required(VERSION 3.10)

project(calRTmtrix)

find_package(Eigen3 REQUIRED)

add_executable(calRTmtrix src/RT_matrix.cpp)
target_link_libraries(calRTmtrix Eigen3::Eigen)