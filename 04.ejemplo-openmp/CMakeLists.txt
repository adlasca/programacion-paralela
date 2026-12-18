cmake_minimum_required(VERSION 3.16)

project(EjemploOpenMp)
find_package(fmt CONFIG REQUIRED)

#pasar configuracion al compilador c/c++
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -fopenmp")

add_executable(ejemplo-openmp main.cpp)

target_link_libraries(ejemplo-openmp PRIVATE fmt::fmt)


#target_link_libraries(FractalJulia PRIVATE fmt::fmt
#   SFML::Network SFML::Graphics SFML::Window SFML::Audio SFML::System)