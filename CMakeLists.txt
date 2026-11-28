cmake_minimum_required(VERSION 3.16)

project(LibCore
    VERSION 0.1.0
    LANGUAGES C
)

set(CMAKE_C_STANDARD 17)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS OFF)

add_library(libcore
    src/libcore.c
)

target_include_directories(libcore
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/include
)

add_executable(test_status
    examples/test_status.c
)

target_link_libraries(test_status
    PRIVATE libcore
)