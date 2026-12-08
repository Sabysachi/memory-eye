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
