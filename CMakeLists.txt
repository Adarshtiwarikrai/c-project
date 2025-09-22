cmake_minimum_required(VERSION 3.15)
project(crow_app LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Point CMake to vcpkg toolchain
set(CMAKE_TOOLCHAIN_FILE "C:/Users/adars/vcpkg/scripts/buildsystems/vcpkg.cmake" CACHE STRING "Vcpkg toolchain file")

# Find asio installed via vcpkg
find_package(asio CONFIG REQUIRED)
find_package(libpqxx CONFIG REQUIRED)

# Add Crow headers (you downloaded manually)
include_directories(${CMAKE_CURRENT_SOURCE_DIR}/Crow/include)
include_directories(${CMAKE_CURRENT_SOURCE_DIR}/include)


# Add executable
add_executable(crow_app main.cpp)

# Link asio and Winsock
target_link_libraries(crow_app PRIVATE asio ws2_32 mswsock)

target_link_libraries(crow_app PRIVATE asio ws2_32 mswsock libpqxx::pqxx)
