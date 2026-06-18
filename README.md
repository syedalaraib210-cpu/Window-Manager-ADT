# 🖥️ Window Manager ADT — Qt C++ Application


A graphical **Window Manager** simulation built in C++ using the Qt framework,
implementing a **Doubly Linked List** ADT to manage windows — where the head
node always represents the currently active window.

---

## 👩‍💻 Author
**Syeda Laraib** — [@Syedalaraib210](https://github.com/Syedalaraib210)
> PUCIT Lahore — Data Structures & Algorithms Assignment 2

---

## 💡 Core Concept

The Window Manager uses a **Doubly Linked List** where:
- **Head node** = currently active window (highlighted in yellow)
- **Activating** a window moves it to the front of the list
- Each node stores: title, color, size (width/height), and position (x/y)
- Windows are rendered on a canvas in list order (head on top)

[Active Window] ↔ [Window 2] ↔ [Window 3] ↔ ... ↔ nullptr

HEAD

---

## ✨ Features

### 🪟 Window Operations
- **Create Window** — pick a custom color, window appears on canvas
- **Activate Window** — click on canvas OR select from list → moves to front
- **Resize Window** — set custom width and height for active window
- **Delete Window** — remove any selected window from list and canvas

### 🎨 Visual Canvas
- All windows rendered as colored rectangles on a dark canvas
- **Active window** highlighted with yellow border
- Window title displayed in a dark title bar on each window
- Click any window on canvas to activate it instantly

### 📋 Windows List Panel
- Live list showing all windows in order
- Active window marked with **★ [ACTIVE]** label
- Select from list to activate or delete

---

## 🛠️ Tech Stack

| Technology | Usage |
|------------|-------|
| **C++** | Core programming language |
| **Qt Framework** | GUI framework |
| **Doubly Linked List** | Core data structure for window management |
| **QPainter** | Custom canvas rendering |
| **Qt Signals & Slots** | Event-driven programming |

---

## 📂 File Structure

Window-Manager-ADT/

├── main.cpp           # Application entry point

├── windowmanager.h    # Doubly Linked List ADT (WindowNode + WindowManager)

├── mainwindow.h       # GUI — Canvas + MainWindow with controls

└── WindowManager.pro  # Qt project configuration file

---

## 🔧 Data Structure Details

### WindowNode (struct)
```cpp
struct WindowNode {
    QString title;     // Window name
    QColor color;      // Background color
    int width, height; // Window dimensions
    int x, y;          // Canvas position
    WindowNode* prev;  // Previous node
    WindowNode* next;  // Next node
};
```

### WindowManager (class)
| Function | Description |
|----------|-------------|
| `createWindow()` | Creates new node, inserts at head |
| `activateWindow()` | Moves selected node to head |
| `deleteWindow()` | Removes node, fixes pointers |
| `resizeWindow()` | Updates width/height of node |

---

## 🚀 How to Run

### Requirements
- Qt 5.x or Qt 6.x installed
- C++ compiler (MinGW / MSVC / GCC)
- Qt Creator IDE

### Steps
1. Clone the repository:
```bash
git clone https://github.com/Syedalaraib210/Window-Manager-ADT.git
```
2. Open **WindowManager.pro** in **Qt Creator**
3. Click **Build** → **Run** (Ctrl+R)

---

## 📸 Screenshots
*(Add a screenshot of your running application here)*

---

## 🎓 Academic Context
Built as **Assignment 2** for the Data Structures & Algorithms course at
PUCIT Lahore. Demonstrates practical implementation of:
- Doubly Linked List ADT
- Pointer manipulation (insert at head, delete from middle)
- Qt GUI programming with custom canvas rendering
- Object-oriented design with C++ classes and structs
- Event-driven programming with Qt Signals & Slots



