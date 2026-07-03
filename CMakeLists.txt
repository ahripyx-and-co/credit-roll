set(CMAKE_TOOLCHAIN_FILE "C:/vcpkg/scripts/buildsystems/vcpkg.cmake")

cmake_minimum_required(VERSION 3.11)
project(CreditRoll)

set(CMAKE_CXX_STANDARD 17)

# Tell CMake where to find the packages
set(CMAKE_PREFIX_PATH "C:/vcpkg/installed/x64-windows")

find_package(raylib REQUIRED)
find_package(CURL REQUIRED)
find_package(nlohmann_json REQUIRED)

add_executable(${PROJECT_NAME} main.cpp)

target_link_libraries(${PROJECT_NAME} PRIVATE 
    raylib
    CURL::libcurl
    nlohmann_json::nlohmann_json
)