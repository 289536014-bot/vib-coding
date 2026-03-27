cmake_minimum_required(VERSION 3.16)
project(disk_recovery_core LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_library(recovery_engine SHARED
    src/disk_reader.cpp
    src/recovery_engine.cpp
    src/recovery_api.cpp
)

target_include_directories(recovery_engine
    PUBLIC include
    PRIVATE src
)

add_executable(disk_recovery_cli src/main.cpp)
target_include_directories(disk_recovery_cli PRIVATE src)
target_link_libraries(disk_recovery_cli PRIVATE recovery_engine)
