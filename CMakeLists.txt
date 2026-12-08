cmake_minimum_required(VERSION 3.16)
project(SnakeCourseProject LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)

find_package(QT NAMES Qt6 Qt5 REQUIRED COMPONENTS Core Gui Widgets Network Test)
find_package(Qt${QT_VERSION_MAJOR} REQUIRED COMPONENTS Core Gui Widgets Network Test)

add_library(common_logic STATIC
    common/snakelogic.h
    common/snakelogic.cpp
)

target_link_libraries(common_logic PUBLIC Qt${QT_VERSION_MAJOR}::Core)
target_include_directories(common_logic PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/common)

add_executable(snake_client
    client/main.cpp
    client/mainwindow.h
    client/mainwindow.cpp
    client/gameboard.h
    client/gameboard.cpp
)
target_link_libraries(snake_client PRIVATE
    common_logic
    Qt${QT_VERSION_MAJOR}::Core
    Qt${QT_VERSION_MAJOR}::Gui
    Qt${QT_VERSION_MAJOR}::Widgets
    Qt${QT_VERSION_MAJOR}::Network
)

add_executable(snake_server
    server/main.cpp
    server/server.h
    server/server.cpp
)

target_link_libraries(snake_server PRIVATE
    Qt${QT_VERSION_MAJOR}::Core
    Qt${QT_VERSION_MAJOR}::Network
)

enable_testing()
add_executable(snake_tests
    tests/test_logic.cpp
)

target_link_libraries(snake_tests PRIVATE
    common_logic
    Qt${QT_VERSION_MAJOR}::Test
)

add_test(NAME SnakeLogicTests COMMAND snake_tests)

