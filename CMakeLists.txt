cmake_minimum_required(VERSION 3.16)
project(applicationSTATION VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Qt6 REQUIRED COMPONENTS Core Widgets Sql)

qt_standard_project_setup()

qt_add_executable(applicationSTATION
    main.cpp
    mainwindow.cpp
    mainwindow.h
)

target_link_libraries(applicationSTATION PRIVATE
    Qt6::Core
    Qt6::Widgets
    Qt6::Sql
)
