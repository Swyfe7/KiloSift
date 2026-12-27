# KiloSift

[![C++20](https://img.shields.io/badge/C%2B%2B-20-blue.svg)](https://isocpp.org/)
[![Dependencies](https://img.shields.io/badge/dependencies-none-brightgreen.svg)](#architecture)
[![Platform](https://img.shields.io/badge/platform-Windows%20%7C%20Linux%20%7C%20macOS-lightgrey.svg)](#building-from-source)

A lightweight, zero-dependency C++20 file organizer that automatically scans a directory, categorizes files by extension, and moves them into clean uppercase subdirectories inside a master folder.

Built with a decoupled core engine so the terminal application and upcoming desktop GUI share the exact same sorting logic.

---

## Features

- **Zero External Dependencies:** Built purely on the C++20 standard library (`<filesystem>`, `<system_error>`, `<string>`).
- **Instant $O(1)$ File Moves:** Uses `std::filesystem::rename()` for metadata-level moves without copying file bytes on the same drive.
- **Snapshot-First Scanning:** Collects directory entries before mutating the filesystem to prevent iterator invalidation.
- **Non-Throwing Error Handling:** Uses `std::error_code` overloads to isolate locked or inaccessible files without aborting the batch.
- **Decoupled Architecture:** Core scanning and sorting logic is completely separated from I/O, ready for Phase 2 (Qt GUI).

---

## Quick Start

### 1. Place or Run in Target Directory
Open a terminal inside the messy folder you want to organize (or place the `KiloSift` executable inside it) and launch the program:

```bash
./KiloSift
```

### 2. Available Commands

| Command | Action |
| :--- | :--- |
| `--Sort` | Scans the current directory, creates `Sorted Files/<EXT>/`, and moves all matching files. |
| `exit` | Closes the application cleanly once you are done. |

### 3. Example Session

```text
Type --Sort to begin sorting! --Sort

Scanned: 14 | Moved: 12 | Skipped: 2 | Failed: 0

Type exit to quit: exit
```

### Before & After

```text
Before:
Downloads/
├── invoice.pdf
├── photo.JPG
├── notes.txt
└── README

After:
Downloads/
├── README
└── Sorted Files/
    ├── JPG/
    │   └── photo.JPG
    ├── PDF/
    │   └── invoice.pdf
    └── TXT/
        └── notes.txt
```

*(Files without an extension and existing directories are safely skipped.)*

---

## Building from Source

### Prerequisites
- A C++20-compatible compiler (`GCC 10+`, `Clang 11+`, or `MSVC 19.29+`)
- `CMake 3.16+`

### Build Steps

```bash
git clone https://github.com/yourusername/KiloSift.git
cd KiloSift
cmake -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build
```

---

## Architecture

KiloSift separates filesystem traversal, sorting logic, and user interface into independent layers:

```text
KiloSift/
├── Core/
│   ├── include/      # Public headers & data structs (Tracker, SortResult)
│   └── src/          # DirectoryScanner, FileSorter, and path helpers
├── CLI/
│   └── main.cpp      # Interactive terminal frontend
└── CMakeLists.txt
```

- **`DirectoryScanner`:** Snapshots regular files in the target directory while ignoring subdirectories and non-regular entries.
- **`FileSorter`:** Normalizes file extensions to uppercase, creates `Sorted Files/<EXT>/` on demand, checks for destination collisions, and executes moves.

---

## Roadmap

- [x] **Phase 1:** Lightweight C++20 CLI with extension-based sorting
- [ ] **Phase 1.5:** Dry-run preview mode and reversible undo manifest
- [ ] **Phase 2:** Desktop GUI port using the Qt Framework (reusing `Core/` without modification)