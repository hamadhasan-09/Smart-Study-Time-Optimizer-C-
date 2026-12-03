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

    qt_add_executable(TaskStorageTests
        tests/taskstorage_tests.cpp
        src/task.h
        src/taskstorage.h
        src/taskstorage.cpp
    )
    target_link_libraries(TaskStorageTests PRIVATE Qt6::Core)
    add_test(NAME TaskStorageTests COMMAND TaskStorageTests)

    qt_add_executable(TaskDialogTests
        tests/taskdialog_tests.cpp
        src/task.h
        src/taskdialog.h
        src/taskdialog.cpp
    )
    target_link_libraries(TaskDialogTests PRIVATE Qt6::Widgets)
    add_test(NAME TaskDialogTests COMMAND TaskDialogTests)
    set_tests_properties(TaskDialogTests PROPERTIES
        ENVIRONMENT "QT_QPA_PLATFORM=offscreen"
    )

    qt_add_executable(MainWindowSmokeTests
        tests/mainwindow_smoke_tests.cpp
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
    target_link_libraries(MainWindowSmokeTests PRIVATE Qt6::Widgets)
    add_test(NAME MainWindowSmokeTests COMMAND MainWindowSmokeTests)
    set_tests_properties(MainWindowSmokeTests PROPERTIES
        ENVIRONMENT "QT_QPA_PLATFORM=offscreen"
    )
endif()
