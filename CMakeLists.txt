cmake_minimum_required(VERSION 3.10)
project(ATServer)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include_directories(include)

set(SOURCES
    src/main.cpp
    src/command_parser.cpp
    src/dictionary_loader.cpp
    src/tty_handler.cpp
    src/tty_handler.cpp
)

add_executable(at_server ${SOURCES})

