cmake_minimum_required(VERSION 3.13)

project(my-own-shell)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

file(GLOB_RECURSE SOURCE_FILES
    src/*.cpp
)

add_executable(shell ${SOURCE_FILES})

target_compile_definitions(shell PRIVATE
    $<$<CONFIG:Debug>:_GLIBCXX_ASSERTIONS>
)

target_include_directories(shell PRIVATE
    headers
)

target_link_libraries(shell PRIVATE
    readline
)