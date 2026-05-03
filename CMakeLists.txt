cmake_minimum_required(VERSION 3.10)
project(Poisson_2D)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(INMOST_DIR "${CMAKE_CURRENT_SOURCE_DIR}/INMOST-install")

set(SRC "${CMAKE_SOURCE_DIR}/src/Func_Poisson_2D.cpp"
            "${CMAKE_SOURCE_DIR}/src/Func_validation.cpp"
            "${CMAKE_SOURCE_DIR}/src/main.cpp")

find_package(INMOST REQUIRED)

include_directories(${INMOST_INCLUDE_DIRS})
include_directories("${CMAKE_SOURCE_DIR}/include")

link_directories(${INMOST_LIBRARY_DIRS})
add_definitions(${INMOST_DEFINITIONS})

add_executable(solver ${SRC})
target_link_libraries(solver ${INMOST_LIBRARIES})