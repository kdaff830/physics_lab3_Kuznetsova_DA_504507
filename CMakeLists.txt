
cmake_minimum_required(VERSION 3.16)

project(Physics LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(SFML 3 REQUIRED COMPONENTS Graphics Window System)

add_executable(Physics
    Engine.cpp
    CCD.cpp
    MultiRate.cpp
)

target_link_libraries(Physics PRIVATE
    SFML::Graphics
    SFML::Window
    SFML::System
)
