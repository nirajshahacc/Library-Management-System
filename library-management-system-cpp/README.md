# Library Management System

A single-user C++17 console program that keeps a catalogue of books between sessions. It uses the standard library only. This repository contains the console version. A GUI was explored separately.

## Run on Windows

Install a C++17 compiler. With MinGW-w64 on PATH, open PowerShell in this repository and run

```powershell
g++ --version
g++ -std=c++17 -Wall -Wextra -Wpedantic src/main.cpp -o library.exe
.\library.exe
```

With Visual Studio C++ Build Tools instead, open Developer PowerShell and use

```powershell
cl /std:c++17 /EHsc /W4 src\main.cpp /Fe:library.exe
.\library.exe
```

On Linux or macOS use the g++ command above with -o library, then run ./library.

## Try the menu

1. Choose 1. Enter a unique ID from 1 to 999999, a title and an author.
2. Choose 2 to see all books in ID order. Choose 3 for an exact ID or a partial title or author. Letter matching ignores ASCII case.
3. Choose 4 to edit a record by ID. Press Enter to keep a field unchanged.
4. Choose 5 to delete by ID. Only y or Y confirms. Choose 0 to quit.

### Sample terminal session

```text
LIBRARY
1 Add   2 List   3 Search   4 Update   5 Delete   0 Exit
Choice: 1
Book ID: 42
Title: Atlas
Author: N. Example
Saved.

LIBRARY
1 Add   2 List   3 Search   4 Update   5 Delete   0 Exit
Choice: 3
ID, title or author: atl
42 | Atlas | N. Example
```

## Structure and storage

- `src/main.cpp` defines the book structure, input checks, file operations, search and menu.
- `tests/check.py` runs a temporary catalogue through the compiled program.
- `books.txt` appears in the working directory on the first save. Git ignores it and the temporary write file.
- `.gitignore`, `LICENSE` and this README cover local files, reuse and setup.

The map uses book IDs as keys. Each line on disk holds an ID and two quoted fields. A save writes a temporary file first. Invalid records stop loading so you can inspect the original. Run one instance at a time from the same writable directory. Fields accept up to 160 bytes without tabs.

## Verify

With Python 3 installed, run `py tests/check.py .\library.exe` from the root. The script checks validation, duplicate IDs, quoted text, updates, deletion, persistence, interrupted input and damaged files. Python is optional for normal use.

## Screenshots and next steps

Use sample books, restart and capture a search result with Win + Shift + S. Save it as docs/search.png before linking it in this README. Avoid showing real reader records.

Possible extensions include loan and return dates, Unicode-aware searching and a separate GUI. See LICENSE for MIT terms.
