cmake_minimum_required(VERSION 3.21)

project(SmartStudyTimeOptimizer VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTORCC ON)

find_package(Qt6 REQUIRED COMPONENTS Widgets)

qt_add_executable(SmartStudyTimeOptimizer
    src/main.cpp
    src/mainwindow.h
    src/mainwindow.cpp
    src/task.h
    src/taskdialog.h
    src/taskdialog.cpp
    src/taskstorage.h
    src/taskstorage.cpp
    src/studyplanner.h
    src/studyplanner.cpp
)

target_link_libraries(SmartStudyTimeOptimizer PRIVATE Qt6::Widgets)

include(CTest)

if(BUILD_TESTING)
    qt_add_executable(SmartStudyTimeOptimizerTests
        tests/studyplanner_tests.cpp
        src/task.h
        src/studyplanner.h
        src/studyplanner.cpp
    )

    target_link_libraries(SmartStudyTimeOptimizerTests PRIVATE Qt6::Core)
    add_test(NAME StudyPlannerTests COMMAND SmartStudyTimeOptimizerTests)
endif()
