#include <iostream>
#include <algorithm>
#include <vector>
using namespace std;

class process {
public:
    int pid;
    int burst_time;
    int arrival_time;
    int turnaround_time;
    int waiting_time;
    int completion_time;
};

bool myCompare(process p1, process p2) {
    return p1.burst_time < p2.burst_time;
}

int main() {
    int n;
    cout << "Enter the number of processes: ";
    cin >> n;
    vector<process> arr(n);
    int total_turnaround_time = 0;
    int total_waiting_time = 0;
    float avg_waiting_time;
    
    for (int i = 0; i < n; i++) {
        cout << "Enter arrival time of process " << i + 1 << ": ";
        cin >> arr[i].arrival_time;
        cout << "Enter burst time of process " << i + 1 << ": ";
        cin >> arr[i].burst_time;
        arr[i].pid = i + 1;
    }
    
    // Sort processes by arrival time initially
    sort(arr.begin(), arr.end(), [](const process& p1, const process& p2) {
        return p1.arrival_time < p2.arrival_time;
    });
    
    vector<process> ready_queue;
    int current_time = 0;
    int completed = 0;
    vector<bool> is_completed(n, false);
    
    while (completed < n) {
        // Add arrived processes to ready queue
        for (int i = 0; i < n; i++) {
            if (!is_completed[i] && arr[i].arrival_time <= current_time) {
                ready_queue.push_back(arr[i]);
            }
        }
        
        if (ready_queue.empty()) {
            current_time++;
            continue;
        }
        
        // Sort ready queue by burst time
        sort(ready_queue.begin(), ready_queue.end(), myCompare);
        
        // Execute the shortest job
        process current = ready_queue[0];
        ready_queue.erase(ready_queue.begin());
        
        // Find the process in original array
        int idx = -1;
        for (int i = 0; i < n; i++) {
            if (arr[i].pid == current.pid) {
                idx = i;
                break;
            }
        }
        
        arr[idx].waiting_time = current_time - arr[idx].arrival_time;
        arr[idx].completion_time = current_time + arr[idx].burst_time;
        arr[idx].turnaround_time = arr[idx].completion_time - arr[idx].arrival_time;
        
        current_time = arr[idx].completion_time;
        is_completed[idx] = true;
        completed++;
        
        total_turnaround_time += arr[idx].turnaround_time;
        total_waiting_time += arr[idx].waiting_time;
    }
    
    avg_waiting_time = (float)total_waiting_time / n;
    
    cout << endl
         << "Process ID\t"
         << "Arrival Time\t"
         << "Burst Time\t"
         << "Turn Around Time\t"
         << "Waiting Time\t" << endl
         << endl;
    
    for (int i = 0; i < n; i++) {
        cout << " " << arr[i].pid << "\t\t "
             << arr[i].arrival_time << "\t\t "
             << arr[i].burst_time << "\t\t\t"
             << arr[i].turnaround_time << "\t\t "
             << arr[i].waiting_time << "\t" << endl
             << endl;
    }
    
    cout << "Average Waiting Time = " << avg_waiting_time << endl;
    cout << endl;
    return 0;
}