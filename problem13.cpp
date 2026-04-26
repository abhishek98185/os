#include <iostream>
#include <cmath>

using namespace std;

int main() {
    int total_tasks, current_pos;

    cout << "Enter the number of requests: ";
    cin >> total_tasks;

    int queue[total_tasks];

    cout << "Enter the requests: ";
    for (int j = 0; j < total_tasks; ++j) {
        cin >> queue[j];
    }

    cout << "Enter initial position of R/W head: ";
    cin >> current_pos;

    int total_movement = 0;
    cout << current_pos << " -> ";

    for (int j = 0; j < total_tasks; j++) {
        int distance = abs(queue[j] - current_pos);
        
        cout << queue[j] << " Seek Operations: " << distance << "\n";
        
        if (j != total_tasks - 1) {
            cout << queue[j] << " -> ";
        }

        total_movement += distance;
        current_pos = queue[j];
    }

    cout << "Total seek operations: " << total_movement << "\n";

    return 0;
}