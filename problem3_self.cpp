#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

struct Process {
    int id;
    int burst;
    int priority;
    int arrival;
    int wait;
    int turn;
};

bool comparePriority(const Process& p1, const Process& p2) {
    return p1.priority < p2.priority;
}

int main() {
    int n;
    cout << "Enter number of processes: ";
    cin >> n;

    vector<Process> processes(n);
    
    cout << "Enter burst time and priority and arrival time for each process:\n";
    for (int i = 0; i < n; i++) {
        processes[i].id = i + 1;
        cout << "Process " << i + 1 << " - Burst time: ";
        cin >> processes[i].burst;
        cout << "Priority (lower number = higher priority): ";
        cin >> processes[i].priority;
        cout << "Arrival time: ";
        cin >> processes[i].arrival;
    }

    // Sort processes by arrival time initially
    sort(processes.begin(), processes.end(), [](const Process& p1, const Process& p2) {
        return p1.arrival < p2.arrival;
    });

    vector<Process> ready_queue;
    int current_time = 0;
    int completed = 0;
    vector<bool> is_completed(n, false);
    float totalw = 0, totalt = 0;

    while (completed < n) {
        // Add arrived processes to ready queue
        for (int i = 0; i < n; i++) {
            if (!is_completed[i] && processes[i].arrival <= current_time) {
                ready_queue.push_back(processes[i]);
                is_completed[i] = true; // Mark as added to avoid duplicates
            }
        }

        if (ready_queue.empty()) {
            current_time++;
            continue;
        }

        // Sort ready queue by priority (lower number = higher priority)
        sort(ready_queue.begin(), ready_queue.end(), comparePriority);

        // Execute the highest priority process
        Process current = ready_queue[0];
        ready_queue.erase(ready_queue.begin());

        // Find the process in original array to update
        int idx = current.id - 1;
        processes[idx].wait = current_time - processes[idx].arrival;
        processes[idx].turn = processes[idx].wait + processes[idx].burst;

        current_time += processes[idx].burst;
        completed++;

        totalw += processes[idx].wait;
        totalt += processes[idx].turn;
    }

    // Output
    cout << "\nProcess\tBurst\tPriority\tArrival\tWaiting\tTurnaround\n";
    for (int i = 0; i < n; i++) {
        cout << "P" << processes[i].id << "\t" << processes[i].burst << "\t"
             << processes[i].priority << "\t\t" << processes[i].arrival << "\t"
             << processes[i].wait << "\t" << processes[i].turn << endl;
    }

    cout << "\nAverage Waiting Time: " << totalw / n;
    cout << "\nAverage Turnaround Time: " << totalt / n;

    return 0;
}