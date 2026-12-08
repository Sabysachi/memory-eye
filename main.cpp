#include <iostream>
#include <vector>
#include "paging_core.h"
#include "optimal_algo.h"
#include "contiguous_alloc.h"

using namespace std;

void printMenu() {
    cout << "\n" << BOLD << "================ MEMORY EYE SIMULATOR ================" << RESET << "\n";
    cout << "1. Create Process\n";
    cout << "2. Terminate Process (Free Frames)\n";
    cout << "3. Access Single Page (Step-by-Step)\n";
    cout << "4. Run Page Reference String (FIFO / LRU)\n";
    cout << "5. Translate Logical Address -> Physical Address (MMU)\n";
    cout << "6. Switch Replacement Algorithm (FIFO / LRU)\n";
    cout << "7. View Physical Memory & All Page Tables\n";
    cout << "8. View Statistics Report\n";
    cout << "9. Run Optimal Page Replacement\n";
    cout << "10.Run Contiguous Allocation (First / Best / Worst Fit)\n";
    cout << "0. Exit\n";
    cout << "Select Option: ";
}

int main() {
    int ram_size, frame_size;
    cout << BOLD << "=== Initialize Physical Memory (RAM) ===" << RESET << "\n";
    cout << "Enter Total RAM Size in Bytes (e.g., 16 or 12): ";
    cin >> ram_size;
    cout << "Enter Frame/Page Size in Bytes (e.g., 2 or 4): ";
    cin >> frame_size;

    if (ram_size <= 0 || frame_size <= 0 || ram_size < frame_size) {
        cout << RED << "Invalid RAM or Frame size!\n" << RESET;
        return 1;
    }

    MemorySimulator sim(ram_size, frame_size);
    cout << GREEN << "Initialized " << (ram_size / frame_size) << " Physical Frames.\n" << RESET;

    int choice;
    while (true) {
        printMenu();
        if (!(cin >> choice)) {
            cin.clear();
            cin.ignore(10000, '\n');
            cout << RED << "Invalid input! Please enter a number.\n" << RESET;
            continue;
        }

        if (choice == 0) {
            cout << "Exiting Memory Eye...\n";
            break;
        }
        else if (choice == 1) {
            int pid, pages;
            string name;
            cout << "Enter Process ID (int), Name (e.g. P1), and Number of Pages: ";
            cin >> pid >> name >> pages;
            sim.createProcess(pid, name, pages);
        }
        else if (choice == 2) {
            int pid;
            cout << "Enter Process ID to terminate: ";
            cin >> pid;
            sim.terminateProcess(pid);
        }
        else if (choice == 3) {
            int pid, page;
            cout << "Enter Process ID and Page Number to access: ";
            cin >> pid >> page;
            sim.accessPage(pid, page);
            sim.printCompactFrames();
        }
        else if (choice == 4) {
            int pid, count;
            cout << "Enter Process ID: ";
            cin >> pid;
            cout << "How many page requests in reference string? ";
            cin >> count;
            vector<int> refs(count);
            cout << "Enter space-separated page numbers (e.g., 7 0 1 2 0 3 0 4 2 3 0 3 2): ";
            for (int i = 0; i < count; i++) cin >> refs[i];
            sim.runReferenceString(pid, refs);
        }
        else if (choice == 5) {
            int pid, laddr;
            cout << "Enter Process ID and Logical Address (in Bytes): ";
            cin >> pid >> laddr;
            sim.translateAddress(pid, laddr);
        }
        else if (choice == 6) {
            int algo_choice;
            cout << "Choose Algorithm (1 = FIFO, 2 = LRU): ";
            cin >> algo_choice;
            if (algo_choice == 1) sim.setAlgorithm("FIFO");
            else if (algo_choice == 2) sim.setAlgorithm("LRU");
            else cout << RED << "Invalid choice!\n" << RESET;
        }
        else if (choice == 7) {
            sim.printTables();
        }
        else if (choice == 8) {
            sim.printStats();
        }
        else if (choice == 9) {
            runOptimalSimulator();
        }
        else if (choice == 10) {
            //runContiguousAllocation();
        }
        else {
            cout << RED << "Invalid option! Try again.\n" << RESET;
        }
    }

    return 0;
}
