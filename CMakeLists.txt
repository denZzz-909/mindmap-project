cmake_minimum_required(VERSION 3.16)

project(MindMapProject LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(CMAKE_PREFIX_PATH "C:/Qt/6.12.1/mingw_64")

set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTORCC ON)

find_package(Qt6 COMPONENTS Widgets REQUIRED)
find_package(GTest REQUIRED)

add_executable(MindMapApp
    src/main.cpp
    src/MindMap.cpp
    src/MindMap.h
    src/MainWindow.cpp
    src/MainWindow.h
    src/NodeItem.cpp
    src/NodeItem.h
    src/EdgeItem.cpp
    src/EdgeItem.h
    src/ZoomableView.h    
)

target_link_libraries(MindMapApp PRIVATE Qt6::Widgets)

set(CMAKE_NO_SYSTEM_FROM_IMPORTED ON)

enable_testing()
add_executable(MindMapTests
    tests/test_mindmap.cpp
    src/MindMap.cpp
)

target_link_libraries(MindMapTests PRIVATE GTest::gtest_main)

include(GoogleTest)
gtest_discover_tests(MindMapTests DISCOVERY_MODE PRE_TEST)