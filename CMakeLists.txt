cmake_minimum_required(VERSION 3.20)
project(Chip_Design)

set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -Wall -Wpedantic -Werror -Wextra -O3")
set(CMAKE_CXX_STANDARD 20)

set(MAIN_FILE ${CMAKE_CURRENT_SOURCE_DIR}/src/main.cpp)

file(GLOB_RECURSE SOURCE_FILES "src/**.cpp" "src/**.h")

list(REMOVE_ITEM SOURCE_FILES ${MAIN_FILE})

add_executable(net-models ${SOURCE_FILES} src/main.cpp)
