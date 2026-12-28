
```markdown
# OS-Multithreaded-Height-Sorter

![C++](https://img.shields.io/badge/Language-C%2B%2B-00599C?style=flat&logo=cplusplus)
![Platform](https://img.shields.io/badge/Platform-Windows%20(Win32%20API)-0078D6?style=flat&logo=windows)
![License](https://img.shields.io/badge/License-MIT-green.svg)

A **Win32 API multithreaded C++** application that solves a constraint-satisfaction height-ordering problem by minimizing the number of paradoxes (violated conditions) through parallel random search within a user-specified runtime.

---

## 📌 Problem Overview

Given a list of individuals, their heights, and a set of ordering constraints of the form `(first, middle, last)`, the goal is to find an assignment of heights that satisfies as many conditions as possible.

A condition `(first, middle, last)` is **satisfied** if the height of `middle` lies strictly between the heights of `first` and `last`:

$$(H_{\text{first}} < H_{\text{middle}} < H_{\text{last}}) \quad \lor \quad (H_{\text{last}} < H_{\text{middle}} < H_{\text{first}})$$

Every condition that fails this rule counts as **1 paradox**. The application runs across all logical CPU cores simultaneously to find an assignment with the **lowest possible paradox count** before the timer expires (or stops immediately for a thread if it reaches `0` paradoxes).

---

## ✨ Features

- **Dynamic Core Detection:** Automatically detects the number of logical processors using `GetSystemInfo` and spawns one worker thread per core via `CreateThread`.
- **Parallel Random Search:** Each worker thread maintains its own independent `std::mt19937` Mersenne Twister engine seeded by `std::random_device` to continuously shuffle height assignments and track its local minimum paradox count.
- **Timed Execution & Countdown:** Uses `std::chrono::steady_clock` to run for the user-defined duration in seconds, displaying a live console countdown before signaling threads to terminate.
- **Clean Thread Synchronization:** Waits for all worker threads to finish via `WaitForSingleObject` and properly releases handles with `CloseHandle`.
- **Interactive CLI Menu:** After completion, lets you inspect:
  1. The overall best height order and the thread index that found it.
  2. The best height orders discovered by every individual thread.
  3. A summary of the minimum paradox count achieved by each thread.

---

## 📂 Project Structure

```text
OS-Multithreaded-Height-Sorter/
├── threads.cpp   # Main C++ source code (Win32 API multithreading implementation)
├── main.txt      # Primary input dataset
├── test.txt      # Sample/test input dataset
├── README.md     # Project documentation
└── LICENSE       # MIT License

```

---

## 📝 Input File Format (`main.txt` / `test.txt`)

The input file follows a structured plain-text format:

```text
<numNames> <numConditions>
<name_0> <name_1> ... <name_N-1>
<height_0> <height_1> ... <height_N-1>
A<first> A<middle> A<last>
...

```

### Example

```text
5 2
Ali Sara Reza Mina Omid
180 165 172 160 175
A0 A2 A1
A3 A1 A4

```

*Note: Each token in the conditions (e.g., `A0`, `A2`) strips the leading prefix character and parses the integer index (`0`, `2`, etc.).*

---

## 🛠️ Build & Run

### Prerequisites

* **Windows OS** (required for `<Windows.h>` and Win32 threading APIs)
* **Visual Studio** (MSVC) or a Windows C++ compiler such as **MinGW-w64 (`g++`)**

### Option 1: Using `g++` (MinGW)

```bash
g++ -O2 threads.cpp -o threads.exe
./threads.exe

```

### Option 2: Using Visual Studio

1. Create a new **Console App (C++)** project and add `threads.cpp` to the project.
2. Ensure `main.txt` is placed in the working directory (next to the executable or project file).
* *Tip: Update the file path in `readMainFile()` to `"main.txt"` (relative path) if running from a different machine.*


3. Build and run (`Ctrl + F5`).

### Usage

1. When prompted, enter the desired execution time in seconds:
```text
input a time for run (seconds):
10

```


2. Wait for the countdown to finish.
3. Navigate the interactive menu to view results:
```text
the lowest paradox = >> 0 <<

1. Show the best heights order
2. show full childes heights orders
3. show paradox for each childe
0. Exit

```



---

## 🔗 Related Projects

* [OS-Multiprocess-Height-Sorter](https://www.google.com/search?q=https://github.com/DarkWinter83/OS-Multiprocess-Height-Sorter) — Multiprocessing version of the same problem implemented with Win32 shared memory and child processes.

---

## 📄 License

This project is licensed under the **MIT License** — see the [LICENSE](https://www.google.com/search?q=LICENSE) file for details.

```

---

بعد از ذخیره کردنش در پوشه‌ی `OS project 2`، با این سه دستور بفرستش روی گیت‌هاب:

```bash
git add README.md
git commit -m "Add comprehensive README.md"
git push

```
