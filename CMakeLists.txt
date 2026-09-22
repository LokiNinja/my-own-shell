cmake_minimum_required(VERSION 3.13)

#TODO: change
project(shell-starter-cpp)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

file(GLOB_RECURSE SOURCE_FILES
    src/*.cpp
)

add_executable(shell ${SOURCE_FILES})

target_include_directories(shell PRIVATE
    headers
)

target_link_libraries(shell PRIVATE
    readline
)