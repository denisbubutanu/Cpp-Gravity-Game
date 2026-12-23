cmake_minimum_required(VERSION 3.20)
project(PlanetSim LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(planet_sim
    main.cpp
    Planet.cpp
    2body.cpp
    rk4.cpp 
    System.cpp
    leapfrog.cpp
)

target_include_directories(planet_sim PRIVATE
    "${CMAKE_CURRENT_SOURCE_DIR}"
)

if(MSVC)
    target_compile_options(planet_sim PRIVATE /W4)
else()
    target_compile_options(planet_sim PRIVATE -Wall -Wextra)
endif()