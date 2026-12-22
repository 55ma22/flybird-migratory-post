cmake_minimum_required(VERSION 3.21)

project(FlyBird VERSION 0.1 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTORCC ON)

find_package(Qt6 6.9 REQUIRED COMPONENTS Widgets Multimedia Test)

qt_add_executable(FlyBird
    src/main.cpp
    src/control/Game.h
    src/control/Game.cpp
    resources.qrc
)
set_target_properties(FlyBird PROPERTIES WIN32_EXECUTABLE TRUE)
target_include_directories(FlyBird PRIVATE src)
target_link_libraries(FlyBird PRIVATE Qt6::Widgets Qt6::Multimedia)

enable_testing()

qt_add_executable(FlyBirdTests
    tests/tst_smoke.cpp
    resources.qrc
)
target_link_libraries(FlyBirdTests PRIVATE Qt6::Test Qt6::Core)

add_test(NAME FlyBirdTests COMMAND FlyBirdTests)
