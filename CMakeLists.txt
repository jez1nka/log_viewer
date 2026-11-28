
cmake_minimum_required(VERSION 3.25)

project(LogViewer
    VERSION 1.0.0
    LANGUAGES CXX
)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

find_package(Qt6 REQUIRED COMPONENTS Widgets)

qt_standard_project_setup()

qt_add_executable(log-viewer
    src/main.cpp
    src/app/MainWindow.h
    src/app/MainWindow.cpp

    src/core/LogEntry.h
    src/core/LogParser.h
    src/core/LogParser.cpp

    src/models/LogTableModel.h
    src/models/LogTableModel.cpp

    src/io/LogFileReader.h
    src/io/LogFileReader.cpp
)

target_link_libraries(log-viewer
    PRIVATE
        Qt6::Widgets
)

target_include_directories(log-viewer
    PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/src
)
