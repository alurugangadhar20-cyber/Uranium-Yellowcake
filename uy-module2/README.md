# Uranium Yellowcake (UY) - Module 2
## Main Application Shell

**Native C++ Qt 6 Desktop Application**

---

## Overview

Module 2 implements the main application shell that appears after a user opens a project. It features the **CODE | DESIGN | ADD** navigation system where the project remains persistent while switching between modes.

### Key Features

- **Frameless window** with custom draggable title bar
- **Bottom navigation** with CODE, DESIGN, ADD modes
- **Three distinct workspaces** that switch smoothly
- **Dockable panels** with collapse/float/close functionality
- **Dark theme** with uranium yellow accent (#FFD700)
- **Professional IDE-style** density and appearance
- **Qt Stylesheet (QSS)** for centralized styling

---

## Project Structure

```
uy-module2/
├── CMakeLists.txt              # CMake build configuration
├── src/
│   ├── main.cpp                # Application entry point
│   └── ui/
│       ├── MainWindow.h/cpp    # Main application window
│       ├── TitleBar.h/cpp      # Custom title bar with drag
│       ├── BottomNav.h/cpp     # CODE/DESIGN/ADD navigation
│       ├── Workspace.h/cpp     # Workspace container for each mode
│       ├── DockPanel.h/cpp     # Collapsible dock panels
│       └── Components.h/cpp    # Reusable UI components
├── styles/
│   └── UYStyle.qss             # Centralized Qt stylesheet (860+ lines)
├── resources/
│   └── resources.qrc           # Qt resource file
└── README.md                   # This file
```

---

## Architecture

### Window Layout

```
┌─────────────────────────────────────────────────────────────┐
│ UY │ Project Name          Search...        ●    ─ □ ×      │  ← TitleBar
├─────────────────────────────────────────────────────────────┤
│                                                             │
│                                                             │
│                    WORKSPACE                                │
│   ┌─────────┬───────────────────────┬─────────────┐         │
│   │         │                       │             │         │
│   │ Left    │      Center           │   Right     │         │
│   │ Panel   │      Content          │   Panel     │         │
│   │         │                       │             │         │
│   ├─────────┴───────────────────────┴─────────────┤         │
│   │               Bottom Panel                     │         │
│   └────────────────────────────────────────────────┘         │
│                                                             │
├─────────────────────────────────────────────────────────────┤
│              CODE      DESIGN      ADD                      │  ← BottomNav
└─────────────────────────────────────────────────────────────┘
```

### Component Hierarchy

```
MainWindow
├── TitleBar
│   ├── Logo (UY)
│   ├── Project Name
│   ├── Search Box
│   ├── Notification Button
│   └── Window Controls (Minimize, Maximize, Close)
│
├── QStackedWidget (Workspace)
│   ├── CODE Workspace
│   │   ├── Left Panel (Explorer)
│   │   ├── Center (Editor Tabs + Terminal)
│   │   ├── Right Panel (Properties)
│   │   └── Bottom Panel (Terminal)
│   │
│   ├── DESIGN Workspace
│   │   ├── Left Panel (Layers)
│   │   ├── Center (Canvas)
│   │   ├── Right Panel (Properties)
│   │   └── Bottom Panel (Assets)
│   │
│   └── ADD Workspace
│       ├── Left Panel (Components Library)
│       ├── Center (Search & Preview)
│       ├── Right Panel (Import Options)
│       └── Bottom Panel (Recent Imports)
│
└── BottomNav
    ├── CODE Button
    ├── DESIGN Button
    └── ADD Button
```

---

## Workspaces

### CODE Mode
- **Left Panel**: Project Explorer (file tree)
- **Center**: Editor with tabs (main.cpp, MainWindow.cpp, MainWindow.h)
- **Right Panel**: File properties
- **Bottom Panel**: Terminal output

### DESIGN Mode
- **Left Panel**: Layers tree
- **Center**: Graphics canvas with design preview
- **Right Panel**: Visual properties (X, Y, Width, Height, Fill, Stroke)
- **Bottom Panel**: Assets browser

### ADD Mode
- **Left Panel**: Components library (UI, Layout, Data)
- **Center**: Search interface for components and assets
- **Right Panel**: Import options (File, Folder, Git, Package)
- **Bottom Panel**: Recent imports

---

## UI States

### Mode Switching

Each mode button shows clear visual indication:

| State | Appearance |
|-------|------------|
| Active | Yellow top border + yellow text + darker background |
| Hover | Slightly lighter background + gray text |
| Inactive | Gray text + transparent background |

### Panel States

| State | Description |
|-------|-------------|
| Normal | Full panel visible with content |
| Collapsed | Only header visible, content hidden |
| Hover | Subtle yellow border glow |
| Floating | Panel can detach (visual only) |

---

## Building

### Prerequisites

- CMake 3.16 or higher
- Qt 6.x (Core, Gui, Widgets)
- C++17 compatible compiler

### Build Commands

```bash
cd uy-module2
mkdir build && cd build
cmake .. -DCMAKE_PREFIX_PATH=/path/to/qt6
cmake --build .
./UY_Module2
```

### Linux/Unix

```bash
cd uy-module2
mkdir build && cd build
cmake ..
make -j$(nproc)
./UY_Module2
```

### Windows (with MSVC)

```bash
cd uy-module2
mkdir build && cd build
cmake .. -G "Visual Studio 17 2022"
cmake --build . --config Release
Release\UY_Module2.exe
```

---

## Styling

The application uses a centralized Qt Stylesheet (`styles/UYStyle.qss`) with:

- **Dark neutral background** (#1e1e1e)
- **Uranium yellow accent** (#FFD700)
- **Professional typography** (Segoe UI, 13px)
- **Subtle borders and hover states**
- **No Material Design appearance**

### Color Palette

| Purpose | Color |
|---------|-------|
| Background | #1e1e1e |
| Surface | #252525 |
| Border | #2d2d2d |
| Text Primary | #FFFFFF |
| Text Secondary | #CCCCCC |
| Text Disabled | #666666 |
| Accent | #FFD700 |
| Accent Hover | #FFE44D |
| Destructive | #c0392b |

---

## Reusable Components

Module 2 establishes these reusable components for future modules:

### Buttons
- `UYButton::Primary` - Yellow background, dark text
- `UYButton::Secondary` - Gray background, white text
- `UYButton::Ghost` - Transparent, hover background
- `UYButton::Icon` - Small icon buttons
- `UYButton::Destructive` - Red for delete actions

### Inputs
- `UYLineEdit` - Styled text input with focus state
- `UYComboBox` - Dropdown with custom styling

### Other
- `UYContextMenu` - Popup context menu
- `UYTooltip` - Hover tooltip widget

---

## Technical Details

### Frameless Window

The main window uses `Qt::FramelessWindowHint` to remove the default OS window frame. A custom `TitleBar` widget provides:
- Draggable window movement
- Custom minimize/maximize/close buttons
- Consistent branding across platforms

### Dock Panels

`DockPanel` class provides:
- Collapse/expand toggle
- Float/dock toggle (visual)
- Close/hide functionality
- Hover highlight with yellow border
- Content area for embedding widgets

### Splitters

`QSplitter` is used throughout for resizable panels:
- 1px handle width
- Yellow highlight on hover
- Persistent sizes per session (future enhancement)

---

## Future Enhancements (Not Implemented)

These are UI-only placeholders for future modules:

- Actual panel dragging and reordering
- Tab tear-out and floating windows
- Real file system integration
- Code editor syntax highlighting
- Design canvas manipulation
- Component import/export
- Project persistence
- Settings and preferences
- Keyboard shortcuts
- Multi-window support

---

## License

Part of the Uranium Yellowcake Visual Development Environment.
