# Uranium Yellowcake (UY)

A professional native C++ Qt 6 desktop application for visual development.

## Overview

UY is a unified development environment with three integrated workspaces:

- **CODE** - Professional IDE with project explorer, code editor, and terminal
- **DESIGN** - Figma-like visual design environment with layers, canvas, and properties
- **ADD** - Fast insertion workspace for components, assets, files, and imports

## Project Structure

```
uy-app/
├── src/
│   ├── main.cpp                 # Application entry point
│   ├── core/
│   │   ├── AppContext.h/cpp     # Global application state
│   └── ui/
│       ├── MainWindow.h/cpp     # Main application window
│       ├── TitleBar.h/cpp       # Custom draggable title bar
│       ├── StartupScreen.h/cpp  # Welcome/startup screen
│       └── BottomNav.h/cpp      # CODE/DESIGN/ADD navigation
├── widgets/
│   ├── WorkspaceStack.h/cpp     # Workspace mode switcher
│   ├── CodeWorkspace.h/cpp      # CODE mode UI
│   ├── DesignWorkspace.h/cpp    # DESIGN mode UI
│   ├── AddWorkspace.h/cpp       # ADD mode UI
│   ├── ProjectExplorer.h/cpp    # File tree panel
│   ├── CodeEditor.h/cpp         # Code editor with tabs
│   ├── DesignCanvas.h/cpp       # Visual design canvas
│   ├── LayersPanel.h/cpp        # Layers hierarchy
│   ├── PropertiesPanel.h/cpp    # Properties inspector
│   ├── SearchBox.h/cpp          # Search input component
│   ├── CategoryGrid.h/cpp       # ADD category cards
│   └── ImportDialog.h/cpp       # Import dialog
├── styles/
│   └── UYStyle.qss              # Centralized Qt stylesheet
├── resources/
│   └── resources.qrc            # Qt resource file
├── CMakeLists.txt               # Build configuration
└── README.md
```

## Features

### Module 1 - Startup Screen
- Professional welcome screen with UY branding
- New Project / Open Project primary actions
- Recent projects list with search
- First-launch empty state
- Settings access

### Module 2 - Application Shell
- Frameless window with custom title bar
- Bottom navigation (CODE | DESIGN | ADD)
- Persistent project context across modes
- Dark theme with uranium yellow accent (#FFD700)

### Module 3 - CODE Workspace
- Project explorer with file tree
- Tabbed code editor
- Properties panel
- Bottom panel (Terminal, Output, Problems, Debug Console)

### Module 4 - DESIGN Workspace
- Layers panel with hierarchy
- Visual design canvas with grid
- Properties inspector
- Component system

### Module 5 - ADD Workspace
- Unified search across all content types
- Category grid (Components, Layout, Assets, Files, Backend, Database, Import, Templates, Plugins)
- Import dialog
- Filter functionality

## Build Instructions

### Prerequisites
- CMake 3.16+
- Qt 6.x (Core, Gui, Widgets)
- C++17 compatible compiler

### Building

```bash
cd uy-app
mkdir build && cd build
cmake .. -DCMAKE_PREFIX_PATH=/path/to/qt6
cmake --build .
./UY
```

### Running

After building, run the executable:
- Windows: `UY.exe`
- Linux/macOS: `./UY`

## Design Principles

- **Professional Desktop Software** - Not a web dashboard
- **Dark Theme Default** - Very dark neutral background
- **Subtle Uranium Yellow Accent** - Used sparingly for emphasis
- **No Excessive Branding** - Recognizable without overwhelming yellow
- **Clear Visual Hierarchy** - Primary vs secondary actions
- **Smooth Interactions** - Hover states and transitions

## License

Proprietary - All rights reserved
