cmake_minimum_required(VERSION 3.21)
project(MazeGenerator LANGUAGES CXX)

find_package(SFML 3.1 CONFIG REQUIRED COMPONENTS Graphics)

add_executable(maze-generator src/main.cpp src/maze.cpp)
target_compile_features(maze-generator PRIVATE cxx_std_20)
set_target_properties(maze-generator PROPERTIES CXX_EXTENSIONS OFF)
target_link_libraries(maze-generator PRIVATE SFML::Graphics)
