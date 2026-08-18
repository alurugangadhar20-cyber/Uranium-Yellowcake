# UY Startup Window - Module 1

**Uranium Yellowcake (UY)** - Visual Development Environment

## Overview

This is the **Module 1** implementation of the UY startup screen - a native C++ Qt 6 desktop application. This is a **UI-only prototype** with no backend functionality.

## Features

- **Frameless window** with custom draggable title bar
- **Dark theme** with uranium yellow accent (#FFD700)
- **Professional desktop IDE-style** density
- **Visual hierarchy**: Primary actions (New Project, Open Project) emphasized over secondary (Open Folder, Import Project)
- **Recent projects list** with search functionality
- **Multiple UI states**:
  - State A: First launch (empty state)
  - State B: Recent projects available
  - State C: Search active (filtered results)
  - State D: No search results
  - State E: Project selected (with Open button)

## Project Structure

```
uy-startup/
├── CMakeLists.txt              # Build configuration
├── styles/
│   └── UYStyle.qss             # Centralized Qt Stylesheet (355 lines)
├── resources/
│   └── resources.qrc           # Qt resource file
├── src/
│   ├── main.cpp                # Application entry point
│   └── ui/
│       ├── StartupWindow.h/cpp # Main window component
│       ├── TitleBar.h/cpp      # Custom title bar with window controls
│       ├── BrandHeader.h/cpp   # UY logo and branding
│       ├── ActionPanel.h/cpp   # Primary and secondary action buttons
│       ├── RecentProjectsPanel.h/cpp  # Projects list with search
│       └── ProjectItem.h/cpp   # Individual project item widget
└── README.md                   # This file
```

## Building

### Prerequisites

- CMake 3.16 or later
- Qt 6.x (Widgets module)
- C++17 compatible compiler

### Build Instructions

```bash
cd uy-startup
mkdir build && cd build
cmake .. -DCMAKE_PREFIX_PATH=/path/to/qt6
cmake --build .
```

Or with Qt Creator:
1. Open `CMakeLists.txt`
2. Configure with your Qt 6 kit
3. Build and run

### Running

```bash
./UYStartup
```

## Design Specifications

### Colors

| Element | Color |
|---------|-------|
| Background | #1A1A1A |
| Surface | #1E1E1E, #252525 |
| Border | #333333, #3A3A3A |
| Text Primary | #E0E0E0, #FFFFFF |
| Text Secondary | #808080, #606060 |
| Accent (Uranium Yellow) | #FFD700 |

### Typography

- Font: Segoe UI, Roboto, Ubuntu (system sans-serif)
- Logo: 64px bold
- Product Name: 28px light
- Section Titles: 16px semibold
- Body: 14px regular
- Small: 11-12px

### Spacing

- Window margins: 20px
- Component spacing: 12-16px
- Button padding: 14px vertical, 28px horizontal
- Corner radius: 6px (buttons), 8px (panels)

### Window Size

- Design reference: 1440 × 900
- Minimum size: 1200 × 800

## UI States

### State A - First Launch
Shows empty recent projects area with "Create your first UY project" message.

### State B - Recent Projects Available
Displays list of mock projects with name, path, type, and last opened time.

### State C - Search Active
Filters projects as user types in search box.

### State D - No Results
Shows "No projects found - Try another search" message.

### State E - Project Selected
Selected project shows uranium yellow border and "Open" button.

## Components

### TitleBar
- Draggable custom title bar
- Minimize, Maximize, Close buttons
- UY logo text in uranium yellow

### BrandHeader
- Large "UY" logo with gradient effect
- "Uranium Yellowcake" product name
- "Visual Development Environment" subtitle

### ActionPanel
- **Primary buttons**: New Project, Open Project (yellow background)
- **Secondary buttons**: Open Folder, Import Project (dark background)

### RecentProjectsPanel
- Search box with focus state
- Scrollable project list
- Empty state and no-results state widgets

### ProjectItem
- Diamond icon (◇) in uranium yellow
- Project name, path, type badge, last opened
- Hover state with subtle border
- Selected state with accent border and Open button

## Notes

- **UI-only prototype**: Buttons show informational dialogs instead of actual functionality
- **Mock data**: 5 sample projects included for demonstration
- **Centralized styling**: All visual styles in `UYStyle.qss`
- **Component architecture**: Each UI section is a separate QWidget subclass

## License

Part of the Uranium Yellowcake project.
