cmake_minimum_required(VERSION 3.16)

project(02.fractal-dll)

#pasar configuracion al compilador c/c++
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -mavx2")

add_library(fractal-julia  SHARED
palette.cpp
fractal-simd.cpp)


#target_link_libraries(FractalJulia PRIVATE fmt::fmt
#   SFML::Network SFML::Graphics SFML::Window SFML::Audio SFML::System)