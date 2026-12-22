cmake_minimum_required(VERSION 3.16)

project(EjemploMPI)

#pasar configuracion al compilador c/c++
#set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -fopenmp")

find_package(MPI)

message(STATUS "MPI encontrado inc ${MPI_INCLUDE_PATH}")
message(STATUS "MPI encontrado lib ${MPI_CXX_LIBRARIES}")

include_directories(SYSTEM ${MPI_INCLUDE_PATH})

find_package(fmt CONFIG REQUIRED)

add_executable(ejemplo-mpi main.cpp)

target_link_libraries(ejemplo-mpi PRIVATE 
fmt::fmt
MPI::MPI_CXX
${MPI_CXX_LIBRARIES}
)

#-----------------------

add_executable(matrices-mult matrices_mult.cpp)
 
target_link_libraries(matrices-mult PRIVATE 
fmt::fmt
MPI::MPI_CXX
${MPI_CXX_LIBRARIES}
)