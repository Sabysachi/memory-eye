#ifndef PAGING_CORE_H
#define PAGING_CORE_H

#include <iostream>
#include <vector>
#include <string>
#include <iomanip>

using namespace std;

const string RESET  = "\033[0m";
const string GREEN  = "\033[32m";
const string RED    = "\033[31m";
const string CYAN   = "\033[36m";
const string YELLOW = "\033[33m";
const string BOLD   = "\033[1m";

struct Frame {
    int id;
    bool is_free = true;
    int pid = -1;
    int page_num = -1;
    int loaded_time = 0;
    int last_used_time = 0;
};

struct PageTableEntry {
    int frame_num = -1;
    bool valid = false;
};

struct Process {
    int pid;
    string name;
    int num_pages;
    vector<PageTableEntry> page_table;
    int hits = 0;
    int faults = 0;
};

class MemorySimulator {
private:
    int total_ram;
    int frame_size;
    int num_frames;
    int timer = 0;
    int cumulative_hits = 0;
    int cumulative_faults = 0;
    string algo = "FIFO";

    vector<Frame> frames;
    vector<Process> processes;

    int findProcessIndex(int pid) const {
        for (int i = 0; i < (int)processes.size(); i++) {
            if (processes[i].pid == pid) return i;
        }
        return -1;
    }

    int findFreeFrame() const {
        for (int i = 0; i < num_frames; i++) {
            if (frames[i].is_free) return i;
        }
        return -1;
    }

    int findVictimFrame() const {
        int victim = 0;
        for (int i = 1; i < num_frames; i++) {
            if (algo == "FIFO") {
                if (frames[i].loaded_time < frames[victim].loaded_time) {
                    victim = i;
                }
            } else {
                if (frames[i].last_used_time < frames[victim].last_used_time) {
                    victim = i;
                }
            }
        }
        return victim;
    }

public:
    MemorySimulator(int ram, int f_size) {
        total_ram = ram;
        frame_size = f_size;
        num_frames = ram / f_size;
        frames.resize(num_frames);
        for (int i = 0; i < num_frames; i++) {
            frames[i].id = i;
        }
    }

    void setAlgorithm(string new_algo) {
        algo = new_algo;
        cout << CYAN << "[INFO] Algorithm changed to: " << algo << RESET << "\n";
    }

    void createProcess(int pid, string name, int num_pages) {
        if (findProcessIndex(pid) != -1) {
            cout << RED << "[ERROR] PID " << pid << " already exists!\n" << RESET;
            return;
        }
        if (num_pages <= 0) {
            cout << RED << "[ERROR] Number of pages must be positive!\n" << RESET;
            return;
        }
        Process p;
        p.pid = pid;
        p.name = name;
        p.num_pages = num_pages;
        p.page_table.resize(num_pages);
        processes.push_back(p);

        cout << GREEN << "[CREATED] " << name << " (PID: " << pid
             << ") | Pages: " << num_pages << RESET << "\n";
    }

    void terminateProcess(int pid) {
        int idx = findProcessIndex(pid);
        if (idx == -1) {
            cout << RED << "[ERROR] PID " << pid << " not found!\n" << RESET;
            return;
        }

        int freed = 0;
        for (int i = 0; i < num_frames; i++) {
            if (!frames[i].is_free && frames[i].pid == pid) {
                frames[i].is_free = true;
                frames[i].pid = -1;
                frames[i].page_num = -1;
                frames[i].loaded_time = 0;
                frames[i].last_used_time = 0;
                freed++;
            }
        }

        string pname = processes[idx].name;
        processes.erase(processes.begin() + idx);
        cout << YELLOW << "[TERMINATED] " << pname << " removed. Freed " << freed << " frames.\n" << RESET;
    }

    void accessPage(int pid, int page_num) {
        int idx = findProcessIndex(pid);
        if (idx == -1) {
            cout << RED << "[ERROR] PID " << pid << " not found!\n" << RESET;
            return;
        }

        Process& proc = processes[idx];
        if (page_num < 0 || page_num >= proc.num_pages) {
            cout << RED << "[ERROR] Invalid Page Number! Valid: 0 to " << proc.num_pages - 1 << "\n" << RESET;
            return;
        }

        timer++;

        if (proc.page_table[page_num].valid) {
            proc.hits++;
            cumulative_hits++;
            int f_id = proc.page_table[page_num].frame_num;
            frames[f_id].last_used_time = timer;
            cout << GREEN << "[HIT]   " << proc.name << " Page " << page_num
                 << " -> Found in Frame " << f_id << RESET << "\n";
            return;
        }

        proc.faults++;
        cumulative_faults++;
        int target_frame = findFreeFrame();

        if (target_frame != -1) {
            cout << RED << "[FAULT] " << proc.name << " Page " << page_num
                 << " -> Loaded into FREE Frame " << target_frame << RESET << "\n";
        } else {
            target_frame = findVictimFrame();
            int old_pid = frames[target_frame].pid;
            int old_page = frames[target_frame].page_num;
            int old_idx = findProcessIndex(old_pid);

            processes[old_idx].page_table[old_page].valid = false;
            processes[old_idx].page_table[old_page].frame_num = -1;

            cout << RED << "[FAULT] " << proc.name << " Page " << page_num
                 << " -> Replaced [" << processes[old_idx].name << " Page " << old_page
                 << "] in Frame " << target_frame << RESET << "\n";
        }

        frames[target_frame].is_free = false;
        frames[target_frame].pid = pid;
        frames[target_frame].page_num = page_num;
        frames[target_frame].loaded_time = timer;
        frames[target_frame].last_used_time = timer;

        proc.page_table[page_num].valid = true;
        proc.page_table[page_num].frame_num = target_frame;
    }

    void runReferenceString(int pid, const vector<int>& refs) {
        if (findProcessIndex(pid) == -1) {
            cout << RED << "[ERROR] Create the process first!\n" << RESET;
            return;
        }
        cout << "\n" << BOLD << "--- Reference String (" << algo << ") ---" << RESET << "\n";
        for (int page : refs) {
            accessPage(pid, page);
            printCompactFrames();
        }
        printStats();
    }

    void translateAddress(int pid, int logical_addr) {
        int idx = findProcessIndex(pid);
        if (idx == -1) {
            cout << RED << "[ERROR] PID " << pid << " not found!\n" << RESET;
            return;
        }

        int max_addr = processes[idx].num_pages * frame_size - 1;
        if (logical_addr < 0 || logical_addr > max_addr) {
            cout << RED << "[ERROR] Address out of range (0 to " << max_addr << ")!\n" << RESET;
            return;
        }

        int page_num = logical_addr / frame_size;
        int offset   = logical_addr % frame_size;

        cout << CYAN << "\n[MMU] Logical Address = " << logical_addr
             << " -> Page = " << page_num << ", Offset = " << offset << RESET << "\n";

        accessPage(pid, page_num);

        int frame_num = processes[idx].page_table[page_num].frame_num;
        int physical_addr = (frame_num * frame_size) + offset;

        cout << GREEN << "[MMU] Frame = " << frame_num
             << " -> Physical Address = (" << frame_num << " * " << frame_size
             << ") + " << offset << " = " << BOLD << physical_addr << RESET << "\n";
    }

    void printCompactFrames() const {
        cout << "   Frames: ";
        for (int i = 0; i < num_frames; i++) {
            if (!frames[i].is_free) {
                int p_idx = findProcessIndex(frames[i].pid);
                cout << "[" << CYAN << processes[p_idx].name << ":P" << frames[i].page_num << RESET << "] ";
            } else {
                cout << "[ FREE ] ";
            }
        }
        cout << "\n";
    }

    void printTables() const {
        cout << "\n" << BOLD << "=== PHYSICAL MEMORY TABLE ===" << RESET << "\n";
        cout << "Frame#\tStatus\t\tProcess\tPage#\n";
        cout << "----------------------------------------\n";
        for (int i = 0; i < num_frames; i++) {
            cout << i << "\t";
            if (!frames[i].is_free) {
                int p_idx = findProcessIndex(frames[i].pid);
                cout << GREEN << "OCCUPIED\t" << RESET
                     << processes[p_idx].name << "\t" << frames[i].page_num << "\n";
            } else {
                cout << YELLOW << "FREE\t\t-\t-\n" << RESET;
            }
        }

        cout << "\n" << BOLD << "=== PER-PROCESS PAGE TABLES ===" << RESET << "\n";
        for (const auto& p : processes) {
            cout << CYAN << "\nProcess: " << p.name << " (PID: " << p.pid << ")" << RESET << "\n";
            cout << "Page#\tFrame#\tValidBit\n";
            for (int i = 0; i < p.num_pages; i++) {
                cout << i << "\t";
                if (p.page_table[i].valid)
                    cout << p.page_table[i].frame_num << "\t" << GREEN << "1 (Valid)\n" << RESET;
                else
                    cout << "-\t" << RED << "0 (Invalid)\n" << RESET;
            }
        }
    }

    void printStats() const {
        cout << "\n" << BOLD << "=== STATISTICS REPORT (" << algo << ") ===" << RESET << "\n";
        int used_frames = 0;
        for (int i = 0; i < num_frames; i++) {
            if (!frames[i].is_free) used_frames++;
        }

        for (const auto& p : processes) {
            int req = p.hits + p.faults;
            double ratio = (req > 0) ? (100.0 * p.hits / req) : 0.0;
            int p_frames = 0;
            for (int i = 0; i < p.num_pages; i++) {
                if (p.page_table[i].valid) p_frames++;
            }
            cout << p.name << " -> Hits: " << p.hits << ", Faults: " << p.faults
                 << ", Hit Ratio: " << fixed << setprecision(2) << ratio << "%"
                 << ", RAM: " << (p_frames * frame_size) << "B (" << p_frames << " frames)\n";
        }

        int total = cumulative_hits + cumulative_faults;
        double hit_pct = (total > 0) ? (100.0 * cumulative_hits / total) : 0.0;
        double fault_pct = (total > 0) ? (100.0 * cumulative_faults / total) : 0.0;

        cout << "----------------------------------------\n";
        cout << "Total Requests: " << total << " | Total Hits: " << GREEN << cumulative_hits
             << " (" << fixed << setprecision(2) << hit_pct << "%)" << RESET
             << " | Total Faults: " << RED << cumulative_faults
             << " (" << fixed << setprecision(2) << fault_pct << "%)" << RESET << "\n";
        cout << "Total RAM Used: " << used_frames << "/" << num_frames << " frames ("
             << (used_frames * frame_size) << "/" << (num_frames * frame_size) << " Bytes)\n";
    }
};

#endif