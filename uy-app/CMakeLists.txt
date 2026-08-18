cmake_minimum_required(VERSION 3.16)
project(UraniumYellowcake VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)

find_package(Qt6 REQUIRED COMPONENTS Core Gui Widgets)

set(SOURCES
    src/main.cpp
    src/core/AppContext.cpp
    src/ui/MainWindow.cpp
    src/ui/TitleBar.cpp
    src/ui/StartupScreen.cpp
    src/ui/BottomNav.cpp
    src/widgets/WorkspaceStack.cpp
    src/widgets/CodeWorkspace.cpp
    src/widgets/DesignWorkspace.cpp
    src/widgets/AddWorkspace.cpp
    src/widgets/ProjectExplorer.cpp
    src/widgets/CodeEditor.cpp
    src/widgets/DesignCanvas.cpp
    src/widgets/LayersPanel.cpp
    src/widgets/PropertiesPanel.cpp
    src/widgets/SearchBox.cpp
    src/widgets/CategoryGrid.cpp
    src/widgets/ImportDialog.cpp
    src/widgets/Calculator.cpp
)

set(HEADERS
    src/core/AppContext.h
    src/ui/MainWindow.h
    src/ui/TitleBar.h
    src/ui/StartupScreen.h
    src/ui/BottomNav.h
    src/widgets/WorkspaceStack.h
    src/widgets/CodeWorkspace.h
    src/widgets/DesignWorkspace.h
    src/widgets/AddWorkspace.h
    src/widgets/ProjectExplorer.h
    src/widgets/CodeEditor.h
    src/widgets/DesignCanvas.h
    src/widgets/LayersPanel.h
    src/widgets/PropertiesPanel.h
    src/widgets/SearchBox.h
    src/widgets/CategoryGrid.h
    src/widgets/ImportDialog.h
    src/widgets/Calculator.h
)

set(RESOURCES
    resources/resources.qrc
)

add_executable(UY ${SOURCES} ${HEADERS} ${RESOURCES})

target_link_libraries(UY PRIVATE Qt6::Core Qt6::Gui Qt6::Widgets)

target_include_directories(UY PRIVATE ${CMAKE_SOURCE_DIR}/src)

# Copy stylesheet to build directory
file(COPY ${CMAKE_SOURCE_DIR}/styles/UYStyle.qss DESTINATION ${CMAKE_BINARY_DIR})
