cmake_minimum_required(VERSION 3.10)
project(LuminaLang)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED True)

file(GLOB_RECURSE SOURCES "src/*.cpp")

add_executable(Lumina ${SOURCES})

# Link against Winsock for the IDE Server
target_link_libraries(Lumina ws2_32)
