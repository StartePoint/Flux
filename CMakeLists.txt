cmake_minimum_required(VERSION 3.16)
project(Flux LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTORCC ON)

find_package(Qt5 5.14.2 REQUIRED COMPONENTS Core Gui Widgets Test)

enable_testing()
add_subdirectory(src)
add_subdirectory(tests)
