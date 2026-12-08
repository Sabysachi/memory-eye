# Memory Eye: Multi-Process Memory Management Simulator

A terminal-based Operating Systems memory management simulator built in **C++17** for Linux/WSL2. **Memory Eye** visualizes physical RAM allocation across multiple processes, manages per-process page tables, translates logical addresses to physical addresses via a simulated MMU, and evaluates page replacement and contiguous allocation algorithms step by step.

---

## Key Features

### Core Paging & MMU Engine (`paging_core.h`)
* **Physical Memory Modeling:** Configurable total RAM size and frame/page size (`N = RAM Size / Frame Size` frames) with live ownership tracking (`Process ID`, `Page#`, load timestamp, and last-used timestamp).
* **Multi-Process Lifecycle:** Create simulated processes with custom page counts (lazy allocation) and terminate processes to immediately reclaim all occupied physical frames.
* **Per-Process Page Tables:** Maintains independent page tables for every active process mapping `Page# -> Frame#` alongside a `Valid/Invalid` bit.
* **Page Request & Replacement (FIFO & LRU):** Detects **Page Hits** and **Page Faults**, loads pages into free frames, or evicts victim frames using **FIFO** (oldest loaded) or **LRU** (least recently used) policies across active processes.
* **MMU Address Translation:** Converts a process's **Logical Address** into `Page Number = Logical Address / Page Size` and `Offset = Logical Address % Page Size`, resolves frame mapping, and computes `Physical Address = (Frame Number × Page Size) + Offset`.
* **ANSI Color Terminal Visualization & Statistics:** Displays color-coded frame bars after every step, full physical memory and page tables, and detailed per-process and cumulative statistics (Hits, Faults, Hit Ratio %, Fault Ratio %, and RAM usage).

### Extended Algorithm Modules
* **Optimal Page Replacement (`optimal_algo.h`):** Simulates lookahead page replacement by evicting the page needed farthest in the future and reports hit/fault ratios.
* **Contiguous Memory Allocation (`contiguous_alloc.h`):** Simulates fixed/variable partition placement using **First Fit**, **Best Fit**, and **Worst Fit**, calculating both **Internal Fragmentation** and **External Fragmentation**.

---

## Project Structure

```text
memory-eye/
├── Makefile             # Build configuration (g++ -std=c++17)
├── main.cpp             # Interactive CLI menu and input handling
├── paging_core.h        # Core multi-process paging, MMU, FIFO/LRU, and statistics engine
├── optimal_algo.h       # Optimal page replacement simulator module
└── contiguous_alloc.h   # First Fit, Best Fit, and Worst Fit allocation module

```

---

## Getting Started

### Prerequisites

* Linux or Windows Subsystem for Linux (**WSL2** with Ubuntu)
* `g++` (supporting C++17) and `make`

```bash
sudo apt update && sudo apt install -y build-essential

```

### Build & Run

```bash
git clone <your-repository-url>
cd memory-eye
make
./memeye

```

To clean compiled binaries:

```bash
make clean

```

---

## Usage Instructions (Step-by-Step)

### 1. Initialize Physical Memory (RAM)

When `./memeye` starts, enter the total physical RAM size and frame size in bytes (use multiples so RAM divides evenly into frames):

```text
Enter Total RAM Size in Bytes (e.g., 16 or 12): 12
Enter Frame/Page Size in Bytes (e.g., 2 or 4): 4
Initialized 3 Physical Frames.

```

### 2. Create Processes (`Option 1`)

Before accessing pages or translating addresses, create one or more processes by providing a unique integer **PID**, a **Name**, and the **Number of Pages**:

```text
Select Option: 1
Enter Process ID (int), Name (e.g. P1), and Number of Pages: 1 P1 8

```

*(Pages start with `ValidBit = 0` until accessed.)*

### 3. Access Single Pages (`Option 3`) or Run a Reference String (`Option 4`)

* **Single Page Access (`Option 3`):** Enter the PID and page number (`0` to `num_pages - 1`) to observe a `[HIT]` or `[FAULT]` and the updated frame bar:
```text
Select Option: 3
Enter Process ID and Page Number to access: 1 0

```


* **Batch Reference String (`Option 4`):** Enter the PID, total number of requests, and space-separated page numbers:
```text
Select Option: 4
Enter Process ID: 1
How many page requests in reference string? 13
Enter space-separated page numbers (e.g., 7 0 1 2 0 3 0 4 2 3 0 3 2): 7 0 1 2 0 3 0 4 2 3 0 3 2

```



### 4. Switch Between FIFO and LRU (`Option 6`)

The simulator defaults to **FIFO**. Switch policies at any time:

```text
Select Option: 6
Choose Algorithm (1 = FIFO, 2 = LRU): 2

```

### 5. Translate Logical Address to Physical Address (`Option 5`)

Provide a PID and a logical byte address (`0` to `num_pages * frame_size - 1`). The simulated MMU splits the address into Page Number and Offset, loads the page into a frame if not already present, and computes the Physical Address:

```text
Select Option: 5
Enter Process ID and Logical Address (in Bytes): 1 6

```

### 6. Inspect Tables (`Option 7`), View Statistics (`Option 8`), or Terminate (`Option 2`)

* **`Option 7`:** Prints the **Physical Memory Table** (Frame#, Status, Process, Page#) and **Per-Process Page Tables** (Page#, Frame#, ValidBit).
* **`Option 8`:** Displays per-process and total **Hits**, **Faults**, **Hit/Fault Ratios (%)**, and **Active RAM Usage**.
* **`Option 2`:** Enter a PID to remove the process and release its frames back to `FREE`.

### 7. Run Standalone Algorithm Demos (`Option 9` & `Option 10`)

* **Optimal Page Replacement (`Option 9`):** Enter the frame count, reference string length, and page sequence to trace optimal lookahead replacements.
* **Contiguous Memory Allocation (`Option 10`):** Enter memory block sizes, process sizes, and choose `1` (**First Fit**), `2` (**Best Fit**), or `3` (**Worst Fit**) to view block assignments, **Internal Fragmentation**, and **External Free Space**.

---

## Menu Options Summary

| Option | Action | Description |
| --- | --- | --- |
| **1** | Create Process | Register a new process with a unique PID, name, and logical page count. |
| **2** | Terminate Process | Remove a process and release all physical frames it occupies. |
| **3** | Access Single Page | Request a specific page for a process and view the frame state immediately. |
| **4** | Run Page Reference String | Execute a sequence of page requests under the active algorithm (`FIFO` or `LRU`). |
| **5** | Translate Logical Address | Convert a logical byte address into a physical address via the simulated MMU. |
| **6** | Switch Replacement Algorithm | Toggle between **FIFO** (`1`) and **LRU** (`2`). |
| **7** | View Tables | Display the full Physical Memory Table and all Per-Process Page Tables. |
| **8** | View Statistics Report | Show per-process and total Hits, Faults, Hit/Fault Ratios, and RAM usage. |
| **9** | Run Optimal Replacement | Run the lookahead Optimal Page Replacement simulator on a reference string. |
| **10** | Run Contiguous Allocation | Test First Fit, Best Fit, or Worst Fit and inspect internal/external fragmentation. |
| **0** | Exit | Close the simulator. |

---

## Quick Verification Benchmark

Using **12 Bytes RAM** and **4 Bytes Frame Size** (`3 Frames`) with reference string `7 0 1 2 0 3 0 4 2 3 0 3 2`:

* **FIFO:** 3 Hits (`23.08%`), 10 Faults (`76.92%`)
* **LRU:** 4 Hits (`30.77%`), 9 Faults (`69.23%`)
* **Optimal:** 6 Hits (`46.15%`), 7 Faults (`53.85%`)

---

## Contributors

* **Core Paging Engine, MMU & CLI (`main.cpp`, `paging_core.h`, `Makefile`):** Sabysachi Das Tony
* **Optimal Page Replacement Module (`optimal_algo.h`):** Amina Al Adiba
* **Contiguous Allocation & Fragmentation Module (`contiguous_alloc.h`):** Sabbiha Afrin Suchi

```

```
