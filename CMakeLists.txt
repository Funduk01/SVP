cmake_minimum_required(VERSION 3.16)
project(live4 LANGUAGES CXX)

set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_CXX_STANDARD 17)

find_package(Qt6 REQUIRED COMPONENTS Core Widgets Test)

add_library(live_lib
    live.h
    live.cpp
)

target_link_libraries(live_lib PRIVATE Qt6::Core)

add_executable(live4
    main.cpp
    widget.cpp
    widget.h
)

target_link_libraries(live4 PRIVATE
    Qt6::Core
    Qt6::Widgets
    live_lib
)

enable_testing()

add_executable(live_test
    test_live.cpp
)

target_link_libraries(live_test PRIVATE
    Qt6::Test
    live_lib
)

add_test(NAME live_test COMMAND live_test)
