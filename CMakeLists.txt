cmake_minimum_required(VERSION 3.16)

project(CyberShield VERSION 0.1 LANGUAGES CXX)

set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Qt6 REQUIRED COMPONENTS Widgets)

qt_add_executable(CyberShield
    main.cpp
    mainwindow.cpp
    mainwindow.h
    mainwindow.ui

    core/Types.h
    core/HashTable.h
    core/Queue.h
    core/PriorityQueue.h
    core/LinkedList.h
    core/Stack.h
    core/Graph.h
    sim/NetworkSimulator.h
    sim/AttackSimulator.h
    engine/DetectionEngine.h
    app/CyberShieldController.h
    gui/NetworkMapWidget.h
    gui/Theme.h

)

target_include_directories(CyberShield PRIVATE ${CMAKE_SOURCE_DIR})
target_link_libraries(CyberShield PRIVATE Qt6::Widgets)