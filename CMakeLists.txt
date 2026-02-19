cmake_minimum_required(VERSION 3.20)
project(engine LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(SFML COMPONENTS Graphics Window System REQUIRED)

add_executable(engine src/main.cpp)

target_link_libraries(engine PRIVATE
    SFML::Graphics
    SFML::Window
    SFML::System
)
