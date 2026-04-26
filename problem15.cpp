#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int disk_limit = 200;

void executeSCAN(int requests[], int n, int start, string way) {
    int movement = 0;
    int gap, current;
    vector<int> low, high;
    vector<int> path;

    if (way == "left") {
        low.push_back(0);
    } else if (way == "right") {
        high.push_back(disk_limit - 1);
    }

    for (int i = 0; i < n; i++) {
        if (requests[i] < start)
            low.push_back(requests[i]);
        if (requests[i] > start)
            high.push_back(requests[i]);
    }

    sort(low.begin(), low.end());
    sort(high.begin(), high.end());

    int cycles = 2;
    while (cycles--) {
        if (way == "left") {
            for (int i = low.size() - 1; i >= 0; i--) {
                current = low[i];
                path.push_back(current);
                gap = abs(current - start);
                movement += gap;
                start = current;
            }
            way = "right";
        } else if (way == "right") {
            for (int i = 0; i < high.size(); i++) {
                current = high[i];
                path.push_back(current);
                gap = abs(current - start);
                movement += gap;
                start = current;
            }
            way = "left";
        }
    }

    cout << "Total number of seek operations = " << movement << endl;
    cout << "Seek Sequence is" << endl;
    for (int i = 0; i < path.size(); i++) {
        cout << path[i] << endl;
    }
}

int main() {
    int total, initial;
    cout << "Enter size of reference string: ";
    cin >> total;

    int input_arr[total];
    cout << "Enter reference string: ";
    for (int i = 0; i < total; ++i) {
        cin >> input_arr[i];
    }

    string user_dir;
    cout << "Enter direction: ";
    cin >> user_dir;

    cout << "Enter initial position of head: ";
    cin >> initial;

    cout << "\n\nOUTPUT:\n";
    executeSCAN(input_arr, total, initial, user_dir);

    return 0;
}