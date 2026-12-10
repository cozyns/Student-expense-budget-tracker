# UniMAP Student Expense & Budget Tracker

> **Course:** IMJ11304 Computer Programming  
> **Faculty:** Faculty of Intelligent Computing, Universiti Malaysia Perlis (UniMAP)  
> **Group Name:** MAGGIE TOMYAM (Lab Group 1)  
> **Language:** C

A lightweight, PIN-protected console application written in C to help university students track daily expenses, monitor monthly budgets in real time, and export records cleanly for spreadsheet review.

---

## Overview

Many university students rely on fixed monthly allowances, PTPTN loans, or scholarships to cover daily expenses such as campus meals, motorcycle fuel, study materials, and hostel bills. Without a simple, structured way to record and review daily spending, it is easy to overspend early in the month.

**UniMAP Student Expense & Budget Tracker** solves this with:
- **4-digit PIN authentication** with a 3-attempt lockout limit
- **Full expense management** (Add, View, Edit, Delete, Search, Sort) across 6 student categories
- **Real-time budget alerts** (`SAFE`, `WARNING`, `CRITICAL`) and an **ASCII bar chart** breakdown
- **Automatic local persistence** via `user_profile.txt` and Excel-compatible `expenses.csv`
- **Crash-proof input validation** for invalid characters, negative amounts, and empty inputs

---

## Modules & Features

### Module 1 — Security & Validation
- First-time student profile registration (name, monthly budget, 4-digit PIN)
- 4-digit PIN login verification with a 3-attempt lockout
- Monthly budget updates
- Automatic date stamping
- System-wide safe input validation helpers

### Module 2 — Expense Management & File Persistence
- Add, view, edit, and delete expense records
- Categorized tracking across 6 student categories:
  1. `Food & Drinks`
  2. `Transport`
  3. `Study & Books`
  4. `Hostel & Bills`
  5. `Entertainment`
  6. `Others`
- Automatic save/load to `user_profile.txt` and `expenses.csv`

### Module 3 — Analytics, Alerts & Organization
- Spending summary: total spending, average transaction value, and highest expense
- Color-coded budget status alerts:
  - **SAFE (`< 80%`)** — Green
  - **WARNING (`80% – 99%`)** — Yellow
  - **CRITICAL (`>= 100%`)** — Red
- Console ASCII bar chart for category spending visualization
- Keyword/category search and Bubble Sort options (by amount/date)

---

## C Programming Elements Applied

- **Structures (`struct`)** — Student profile and expense record models
- **Functions** — Modular separation across security, CRUD, file I/O, and analytics
- **Pointers** — Passing structs, arrays, and counters by reference
- **Arrays** — Storing loaded expense records and category totals
- **Strings** — Input parsing, category labels, descriptions, and CSV formatting
- **Selection (`if`/`else`, `switch`)** — Menu routing, validation, and alert thresholds
- **Repetition (`for`, `while`, `do-while`)** — Menu loops, PIN retries, file reading, and Bubble Sort

---

## Getting Started

### Prerequisites
- **GCC** (Code::Blocks with MinGW, MSYS2 on Windows, or `gcc` on Linux/macOS), **or**
- **MSVC** (Visual Studio / Developer Command Prompt on Windows)

### Build

#### Option 1: GCC (Command Line / `make`)
From the project root:

```bash
gcc -Wall -Wextra -std=c11 -Iinclude src/main.c src/security.c src/expenses.c src/analytics.c -o tracker
```

Or using `make`:

```bash
make
```

#### Option 2: GCC in Code::Blocks
1. Create a local **Console Application (C)** project inside the repository folder (do not commit `.cbp`/`.layout`/`.depend` files — `.gitignore` ignores them).
2. Right-click the project -> **Add files...** -> select all `.c` files in `src/` and `include/tracker.h`.
3. Open **Project -> Build options -> Search directories -> Compiler** and add `include`.
4. Click **Build & Run**.

#### Option 3: MSVC (Visual Studio / Developer Command Prompt)
From the **Developer Command Prompt for VS** in the project root:

```bat
cl /W4 /Iinclude src\main.c src\security.c src\expenses.c src\analytics.c /Fe:tracker.exe
```

Or in the **Visual Studio** IDE:
1. Create a local Empty C/C++ Project (`.sln`/`.vcxproj` files are ignored by `.gitignore`).
2. Add all `src/*.c` files to **Source Files** and `include/tracker.h` to **Header Files**.
3. Under **Project Properties -> C/C++ -> General -> Additional Include Directories**, add `$(ProjectDir)include`.

### Run
Always run the executable from the **project root** so `data/user_profile.txt` and `data/expenses.csv` resolve correctly:

```bash
# Windows
tracker.exe

# Linux / macOS
./tracker
```

---

## Data Storage

| File | Purpose |
| :--- | :--- |
| `data/user_profile.txt` | Stores registered student profile details, 4-digit PIN, and monthly budget (see `data/user_profile.example.txt`) |
| `data/expenses.csv` | Stores expense records (`ID,Date,Category,Description,Amount`) and opens directly in Microsoft Excel (see `data/expenses.example.csv`) |

---

## Contributing

1. **Branch from `main` by module** — develop on dedicated feature branches (`feat/module-1-security`, `feat/module-2-expenses`, `feat/module-3-analytics`) instead of committing directly to `main`.
2. **Pull before opening a PR** — sync with `main` (`git pull origin main`) and resolve any conflicts locally first.
3. **Verify the build** — confirm all `.c` files compile cleanly with `gcc` or `cl` and test your changes before requesting a merge into `main`.
