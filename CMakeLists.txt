cmake_minimum_required(VERSION 3.16)
project(ParisOlympic2024 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)

find_package(Qt6 REQUIRED COMPONENTS Widgets)

set(SOURCES

        main.cpp
        athlete.cpp
        athlete.h
        linkedlist.cpp
        linkedlist.h
        mainwindow.cpp
        mainwindow.h
        mainwindow.ui
        athlete.csv
    )



add_executable(${PROJECT_NAME} ${SOURCES})
target_link_libraries(${PROJECT_NAME} Qt6::Widgets)
