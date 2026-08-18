cmake_minimum_required(VERSION 3.16)
project(UY_Module2 VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)

find_package(Qt6 REQUIRED COMPONENTS Core Gui Widgets)

qt_standard_project_setup()

set(SOURCES
    src/main.cpp
    src/ui/MainWindow.cpp
    src/ui/TitleBar.cpp
    src/ui/BottomNav.cpp
    src/ui/Workspace.cpp
    src/ui/DockPanel.cpp
    src/ui/Components.cpp
)

set(HEADERS
    src/ui/MainWindow.h
    src/ui/TitleBar.h
    src/ui/BottomNav.h
    src/ui/Workspace.h
    src/ui/DockPanel.h
    src/ui/Components.h
)

qt_add_executable(UY_Module2
    MANUAL_FINALIZATION
    ${SOURCES}
    ${HEADERS}
    resources/resources.qrc
)

target_link_libraries(UY_Module2 PRIVATE Qt6::Core Qt6::Gui Qt6::Widgets)

target_include_directories(UY_Module2 PRIVATE 
    ${CMAKE_SOURCE_DIR}/src
    ${CMAKE_SOURCE_DIR}/resources
)

qt_finalize_executable(UY_Module2)
