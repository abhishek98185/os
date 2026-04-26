#include <iostream>
#include <vector>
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
    int n, tq;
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

    cout << "Enter time quantum: ";
    cin >> tq;

    int time = 0;
    bool done;

    do {
        done = true;
        for (int i = 0; i < n; i++) {
            if (p[i].remaining > 0 && p[i].arrival <= time) {
                done = false;
                if (p[i].remaining > tq) {
                    time += tq;
                    p[i].remaining -= tq;
                } else {
                    time += p[i].remaining;
                    p[i].waiting = time - p[i].arrival - p[i].burst;
                    p[i].turnaround = p[i].waiting + p[i].burst;
                    p[i].remaining = 0;
                }
            }
        }

        if (done) {
            int next_arrival = 1e9;
            for (int i = 0; i < n; i++) {
                if (p[i].remaining > 0 && p[i].arrival > time)
                    next_arrival = min(next_arrival, p[i].arrival);
            }
            if (next_arrival != 1e9)
                time = next_arrival, done = false;
        }
    } while (!done);

    for (int i = 0; i < n; i++)
        if (p[i].turnaround == 0)
            p[i].turnaround = p[i].burst + p[i].waiting;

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