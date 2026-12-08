#ifndef CONTIGUOUS_ALLOC_H
#define CONTIGUOUS_ALLOC_H

#include <iostream>
#include <vector>

using namespace std;

void runContiguousAllocation() {
    int num_blocks, num_procs, algo_choice;
    cout << "\n\033[1m=== CONTIGUOUS MEMORY ALLOCATION ===\033[0m\n";
    cout << "Enter Number of Memory Blocks (Partitions): ";
    cin >> num_blocks;

    if (num_blocks <= 0) {
        cout << "\033[31mInvalid number of blocks!\033[0m\n";
        return;
    }

    vector<int> block_size(num_blocks);
    vector<bool> block_used(num_blocks, false);
    cout << "Enter sizes of " << num_blocks << " blocks (e.g., 100 500 200 300 600): ";
    for (int i = 0; i < num_blocks; i++) cin >> block_size[i];

    cout << "Enter Number of Processes: ";
    cin >> num_procs;
    if (num_procs <= 0) {
        cout << "\033[31mInvalid number of processes!\033[0m\n";
        return;
    }

    vector<int> proc_size(num_procs);
    cout << "Enter sizes of " << num_procs << " processes (e.g., 212 417 112 426): ";
    for (int i = 0; i < num_procs; i++) cin >> proc_size[i];

    cout << "Choose Placement Algorithm (1 = First Fit, 2 = Best Fit, 3 = Worst Fit): ";
    cin >> algo_choice;
    if (algo_choice < 1 || algo_choice > 3) {
        cout << "\033[31mInvalid algorithm choice!\033[0m\n";
        return;
    }

    int internal_frag = 0;
    int unallocated_memory = 0;

    cout << "\nProcess#\tSize\tAllocated Block#\tBlock Size\tInternal Frag\n";
    cout << "---------------------------------------------------------------------\n";

    for (int i = 0; i < num_procs; i++) {
        int chosen_block = -1;

        for (int j = 0; j < num_blocks; j++) {
            if (!block_used[j] && block_size[j] >= proc_size[i]) {
                if (algo_choice == 1) {
                    chosen_block = j;
                    break;
                }
                else if (algo_choice == 2) {
                    if (chosen_block == -1 || block_size[j] < block_size[chosen_block]) {
                        chosen_block = j;
                    }
                }
                else if (algo_choice == 3) {
                    if (chosen_block == -1 || block_size[j] > block_size[chosen_block]) {
                        chosen_block = j;
                    }
                }
            }
        }

        if (chosen_block != -1) {
            block_used[chosen_block] = true;
            int frag = block_size[chosen_block] - proc_size[i];
            internal_frag += frag;
            cout << "P" << (i + 1) << "\t\t" << proc_size[i] << "\tBlock " << (chosen_block + 1)
                 << "\t\t\t" << block_size[chosen_block] << "\t\t" << frag << "\n";
        } else {
            unallocated_memory += proc_size[i];
            cout << "P" << (i + 1) << "\t\t" << proc_size[i] << "\t\033[31mNot Allocated\033[0m\t\t-\t\t-\n";
        }
    }

    int total_free_space = 0;
    for (int j = 0; j < num_blocks; j++) {
        if (!block_used[j]) total_free_space += block_size[j];
    }

    cout << "---------------------------------------------------------------------\n";
    cout << "Total Internal Fragmentation : \033[33m" << internal_frag << "\033[0m\n";
    cout << "Total Free Space (External)  : \033[36m" << total_free_space << "\033[0m";
    if (unallocated_memory > 0 && total_free_space >= unallocated_memory) {
        cout << " (External Fragmentation occurred! Enough total free memory, but not contiguous)";
    }
    cout << "\n";
}

#endif
