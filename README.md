# Browser History Manager

The **Browser History Manager** project simulates a simplified web browser in C, implementing tab management, navigation, and browsing history using custom data structures.  
It provides an in-depth model of how real browsers handle navigation stacks and multiple open tabs.

---

## Overview

The program reads an initial list of available web pages and a sequence of browser operations from an input file (`data/input.txt`), executes them, and writes results to `data/output.txt`.  
It supports creating, switching, and closing tabs, navigating through pages, and printing the current state or full browsing history.

Each tab maintains its own navigation history, while all tabs are managed by the browser in a circular doubly linked list.

---

## Functionality

Supported operations and their behavior:

| Command | Description |
|----------|-------------|
| **NEW_TAB** | Creates a new tab and switches focus to it. |
| **CLOSE** | Closes the current tab (unless it’s tab 0) and moves focus to the previous tab. |
| **OPEN `<id>`** | Switches to an existing tab with the given ID. |
| **NEXT** | Moves to the next tab in the circular list. |
| **PREV** | Moves to the previous tab. |
| **PAGE `<id>`** | Opens a new page in the current tab (pushes the previous one into the backward stack and clears the forward stack). |
| **BACKWARD** | Goes one step backward in history. |
| **FORWARD** | Goes one step forward in history. |
| **PRINT** | Prints the IDs of all open tabs (starting from the current one), followed by the description of the current page. |
| **PRINT_HISTORY `<id>`** | Prints the browsing history for the tab with the given ID (forward → current → backward). |

If an invalid operation is attempted (like closing tab 0 or opening a non-existent page),  
the program prints `403 Forbidden` to the output file.

---

## Implementation Details

### 1. Page Management  
All pages are stored in a singly linked list (`PagesList`) with fields for:
- **id** — integer identifier  
- **url** — string  
- **description** — string with page info  

The list acts as a lookup table for page access by ID.

### 2. Tab Structure  
Each tab stores:
- **id** — unique identifier  
- **currentPage** — pointer to the currently open page  
- **backwardStack** — stack for previously visited pages  
- **forwardStack** — stack for revisited pages  

Tabs are stored in a **circular doubly linked list** with a sentinel node.

### 3. Navigation and History  
Navigation between pages is handled through stack operations:
- `push()` and `pop()` functions manage the backward and forward history.  
- `BACKWARD` and `FORWARD` swap pages between the stacks accordingly.

### 4. Browser Object  
The browser structure holds:
- a pointer to the **current tab**,  
- and the global **tabs list**.  

All high-level operations (open, close, next, prev, page, print) are implemented through the browser context.

---

## Project Structure

```
.
├── LICENSE
├── Makefile
├── README.md
├── checker.sh
├── data
│   ├── input.txt
│   └── output.txt
├── include
│   ├── browser.h
│   ├── page.h
│   ├── stack.h
│   └── tab.h
├── src
│   ├── browser.c
│   ├── browser_ops.c
│   ├── main.c
│   ├── navigation_ops.c
│   ├── page.c
│   ├── print_ops.c
│   ├── stack.c
│   └── tab.c
└── tests
    ├── input/
    └── ref/
```

---

## Compilation and Execution

To build the project, simply run:

```bash
make
```

Then execute it:

```bash
./browser-history-manager
```

The program reads from `data/input.txt` and writes results to `data/output.txt`.

For automated testing (using `checker.sh`):

```bash
make check
```

To clean up all generated files:

```bash
make clean
```

---

## Memory Management

All dynamically allocated memory is released before program termination.  
This includes:
- page descriptions and page nodes  
- stack nodes  
- tab and browser structures  

Valgrind reports no memory leaks under normal execution.

---

## Testing

Testing is automated through `checker.sh`.  
It iterates over test cases located in:
- `tests/input/` — input files (`.in`)  
- `tests/ref/` — reference outputs (`.ref`)  

Each test compares `data/output.txt` with the expected result and checks memory safety using Valgrind.

---

## License

- This project is distributed under the **MIT License**.  
- See [LICENSE](./LICENSE) for details.

---

## Author

- **Carp Andrei-Costin**  
- Faculty of Automatic Control and Computers, **University Politehnica of Bucharest**  
- Developed during the **first academic year (2024–2025)** as part of a **university homework** within the **Data Structures and Algorithms** course, later refactored and published as a modular open-source project.
