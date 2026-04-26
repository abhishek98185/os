#include <iostream>
#include <vector>
#include <climits>
using namespace std;

struct Process {
    int pid;
    int arrival;
    int burst;
    int remaining;
    int waiting;
    int turnaround;
};

int main() {
    int n;
    cout << "Enter number of processes: ";
    cin >> n;

    vector<Process> p(n);

    for (int i = 0; i < n; i++) {
        p[i].pid = i + 1;
        cout << "Enter arrival time of process " << i + 1 << ": ";
        cin >> p[i].arrival;
        cout << "Enter burst time of process " << i + 1 << ": ";
        cin >> p[i].burst;
        p[i].remaining = p[i].burst;
        p[i].waiting = 0;
        p[i].turnaround = 0;
    }

    int completed = 0, time = 0;
    int shortest = -1;
    bool found;

    while (completed != n) {
        int minRemaining = INT_MAX;
        found = false;
        for (int i = 0; i < n; i++) {
            if (p[i].arrival <= time && p[i].remaining > 0 && p[i].remaining < minRemaining) {
                minRemaining = p[i].remaining;
                shortest = i;
                found = true;
            }
        }

        if (!found) {
            time++;
            continue;
        }

        p[shortest].remaining--;
        time++;

        if (p[shortest].remaining == 0) {
            completed++;
            p[shortest].turnaround = time - p[shortest].arrival;
            p[shortest].waiting = p[shortest].turnaround - p[shortest].burst;
        }
    }


    cout << "\nProcess\tArrival\tBurst\tWaiting\tTurnaround\n";
    for (auto proc : p) {
        cout << "P" << proc.pid << "\t"
             << proc.arrival << "\t"
             << proc.burst << "\t"
             << proc.waiting << "\t"
             << proc.turnaround << endl;
    }

    return 0;
}