cmake_minimum_required(VERSION 3.16)
project(UYStartup VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)

find_package(Qt6 REQUIRED COMPONENTS Widgets)

set(SOURCES
    src/main.cpp
    src/ui/StartupWindow.cpp
    src/ui/TitleBar.cpp
    src/ui/BrandHeader.cpp
    src/ui/ActionPanel.cpp
    src/ui/RecentProjectsPanel.cpp
    src/ui/ProjectItem.cpp
)

set(HEADERS
    src/ui/StartupWindow.h
    src/ui/TitleBar.h
    src/ui/BrandHeader.h
    src/ui/ActionPanel.h
    src/ui/RecentProjectsPanel.h
    src/ui/ProjectItem.h
)

set(RESOURCES
    resources/resources.qrc
)

add_executable(${PROJECT_NAME}
    ${SOURCES}
    ${HEADERS}
    ${RESOURCES}
)

target_link_libraries(${PROJECT_NAME} PRIVATE Qt6::Widgets)

target_include_directories(${PROJECT_NAME} PRIVATE ${CMAKE_SOURCE_DIR}/src)
