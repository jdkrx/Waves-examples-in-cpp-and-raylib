cmake_minimum_required(VERSION 3.10)
project(Ondas)

set(CMAKE_CXX_STANDARD 17)

file(GLOB SOURCES "src/*.cpp")

add_executable(${PROJECT_NAME} ${SOURCES})

find_package(raylib REQUIRED)

target_link_libraries(${PROJECT_NAME} raylib GL m pthread dl rt X11)
