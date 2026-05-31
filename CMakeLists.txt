cmake_minimum_required(VERSION 3.22)

project(game-of-life LANGUAGES CXX)

set (CMAKE_CXX_STANDARD 17)
set(EXECUTABLE_NAME ${PROJECT_NAME})
set(LIBRARY_NAME Library)

add_subdirectory(src)
add_subdirectory(app)
