#include <iostream>
#include <cmath>

using namespace std;

struct DiskRequest {
    int track;
    bool processed;
};

int main() {
    int count, start_node;

    printf("Enter the number of requests: ");
    cin >> count;

    DiskRequest job[count];

    cout << "Enter the requests: ";
    for (int i = 0; i < count; ++i) {
        cin >> job[i].track;
        job[i].processed = false;
    }

    cout << "Enter initial position of R/W head: ";
    cin >> start_node;

    int total_seek = 0;
    int current_pos = start_node;
    cout << current_pos << " -> ";

    int remaining = count;
    while (remaining > 0) {
        int shortest_dist = 2147483647; 
        int target_index = -1;

        for (int i = 0; i < count; i++) {
            if (!job[i].processed) {
                int dist = abs(current_pos - job[i].track);
                if (dist < shortest_dist) {
                    shortest_dist = dist;
                    target_index = i;
                }
            }
        }

        job[target_index].processed = true;
        current_pos = job[target_index].track;
        
        cout << current_pos << " Seek Operations: " << shortest_dist << "\n";
        
        if (remaining != 1) {
            cout << current_pos << " -> ";
        }

        total_seek += shortest_dist;
        remaining--;
    }

    cout << "Total seek operations: " << total_seek << "\n";

    return 0;
}