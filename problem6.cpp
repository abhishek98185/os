#include <iostream>
#include <algorithm>
using namespace std;

class process {
public:
    int processno;
    int arrival;
    int burst;
    int burstcpy;
    int wait;
    int turn;
    int completion;

    process() {
        processno = 0;
        arrival = 0;
        burst = 0;
        burstcpy = 0;
        wait = 0;
        turn = 0;
        completion = 0;
    }
};

process p[100];
int n;

// Sort by arrival time
bool compare(process a, process b) {
    return a.arrival < b.arrival;
}

// Find process with largest remaining burst
int findLargest(int time) {
    int idx = -1;
    int maxBurst = -1;

    for (int i = 0; i < n; i++) {
        if (p[i].arrival <= time && p[i].burst > 0) {
            if (p[i].burst > maxBurst) {
                maxBurst = p[i].burst;
                idx = i;
            }
        }
    }
    return idx;
}

// LRTF Execution
void executeLRTF() {
    int time = 0, completed = 0;

    while (completed != n) {

        int idx = findLargest(time);

        if (idx == -1) {
            time++; // CPU idle
            continue;
        }

        cout << "Time " << time << ": P" << p[idx].processno << " executing\n";

        p[idx].burst--; // execute for 1 unit
        time++;

        if (p[idx].burst == 0) {
            p[idx].completion = time;
            completed++;
            cout << "P" << p[idx].processno << " completed at time " << time << "\n";
        }
    }
}

int main() {
    cout << "Enter number of processes: ";
    cin >> n;

    cout << "Enter Process Details (Arrival Time and Burst Time):\n";

    for (int i = 0; i < n; i++) {
        p[i].processno = i + 1;
        cout << "P" << i + 1 << ": ";
        cin >> p[i].arrival >> p[i].burst;
        p[i].burstcpy = p[i].burst;
    }

    // Sort by arrival time
    sort(p, p + n, compare);

    // Execute LRTF
    executeLRTF();

    int totalWT = 0, totalTAT = 0;

    // Calculate WT & TAT
    for (int i = 0; i < n; i++) {
        p[i].turn = p[i].completion - p[i].arrival;
        p[i].wait = p[i].turn - p[i].burstcpy;

        totalWT += p[i].wait;
        totalTAT += p[i].turn;
    }

    // Output
    cout << "\nPNo\tAT\tBT\tCT\tTAT\tWT\n";

    for (int i = 0; i < n; i++) {
        cout << p[i].processno << "\t"
             << p[i].arrival << "\t"
             << p[i].burstcpy << "\t"
             << p[i].completion << "\t"
             << p[i].turn << "\t"
             << p[i].wait << "\n";
    }

    cout << "\nAverage Turnaround Time = " << (float)totalTAT / n;
    cout << "\nAverage Waiting Time = " << (float)totalWT / n;

    return 0;
}