#ifndef OPTIMAL_ALGO_H
#define OPTIMAL_ALGO_H

#include <iostream>
#include <vector>
#include <iomanip>

using namespace std;

int findOptimalVictim(const vector<int>& frames, const vector<int>& refs, int current_index) {
    int victim_idx = 0;
    int farthest_use = -1;

    for (int i = 0; i < (int)frames.size(); i++) {
        int next_use = -1;
        for (int j = current_index + 1; j < (int)refs.size(); j++) {
            if (frames[i] == refs[j]) {
                next_use = j;
                break;
            }
        }
        if (next_use == -1) return i;

        if (next_use > farthest_use) {
            farthest_use = next_use;
            victim_idx = i;
        }
    }
    return victim_idx;
}

void runOptimalSimulator() {
    int num_frames, n;
    cout << "\n\033[1m=== OPTIMAL PAGE REPLACEMENT SIMULATOR ===\033[0m\n";
    cout << "Enter Number of Frames (e.g., 3): ";
    cin >> num_frames;
    cout << "Enter Length of Reference String (e.g., 13): ";
    cin >> n;

    if (num_frames <= 0 || n <= 0) {
        cout << "\033[31mInvalid frames or reference length!\033[0m\n";
        return;
    }

    vector<int> refs(n);
    cout << "Enter Reference String (e.g., 7 0 1 2 0 3 0 4 2 3 0 3 2): ";
    for (int i = 0; i < n; i++) cin >> refs[i];

    vector<int> frames(num_frames, -1);
    int hits = 0, faults = 0;

    for (int i = 0; i < n; i++) {
        int page = refs[i];
        bool found = false;

        for (int f : frames) {
            if (f == page) {
                found = true;
                break;
            }
        }

        if (found) {
            hits++;
            cout << "Page " << page << " -> \033[32m[HIT]  \033[0m Frames: ";
        } else {
            faults++;
            int free_pos = -1;
            for (int j = 0; j < num_frames; j++) {
                if (frames[j] == -1) {
                    free_pos = j;
                    break;
                }
            }

            if (free_pos != -1) {
                frames[free_pos] = page;
            } else {
                int victim = findOptimalVictim(frames, refs, i);
                frames[victim] = page;
            }
            cout << "Page " << page << " -> \033[31m[FAULT]\033[0m Frames: ";
        }

        for (int f : frames) {
            if (f == -1) cout << "[ - ] ";
            else cout << "[ " << f << " ] ";
        }
        cout << "\n";
    }

    double hit_ratio = (100.0 * hits) / n;
    double fault_ratio = (100.0 * faults) / n;
    cout << "----------------------------------------\n";
    cout << "Optimal Hits  : " << hits << " (" << fixed << setprecision(2) << hit_ratio << "%)\n";
    cout << "Optimal Faults: " << faults << " (" << fixed << setprecision(2) << fault_ratio << "%)\n";
}

#endif
