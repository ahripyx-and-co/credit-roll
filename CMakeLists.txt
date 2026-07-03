cmake_minimum_required(VERSION 3.11)
project(raylib_template)

set(CMAKE_C_STANDARD 99)

# Raylib paths
set(RAYLIB_PATH "C:/raylib")

add_executable(app main.cpp)

# Include directories
target_include_directories(app PRIVATE "${RAYLIB_PATH}/include")

# Link libraries
target_link_directories(app PRIVATE "${RAYLIB_PATH}/lib")
target_link_libraries(app raylib user32 gdi32 winmm)