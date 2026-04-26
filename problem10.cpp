#include <iostream>
#include <vector>

using namespace std;

int main() {
    int n, capacity, faults = 0, counter = 0;

    cout << "Enter number of frames: ";
    cin >> capacity;
    cout << "Enter number of pages: ";
    cin >> n;

    vector<int> pages(n);
    vector<int> frames(capacity, -1);
    vector<int> time(capacity, 0); 
    cout << "Enter the page reference string: ";
    for (int i = 0; i < n; i++) cin >> pages[i];

    cout << "\nRequest | Frame State | Status\n";
    cout << "--------------------------------\n";

    for (int i = 0; i < n; i++) {
        int currentPage = pages[i];
        bool found = false;
        int targetIndex = -1;
        for (int j = 0; j < capacity; j++) {
            if (frames[j] == currentPage) {
                found = true;
                counter++; 
                time[j] = counter;
                break;
            }
        }

        if (!found) {
            faults++;
            counter++;
            bool emptySlotFound = false;
            for (int j = 0; j < capacity; j++) {
                if (frames[j] == -1) {
                    targetIndex = j;
                    emptySlotFound = true;
                    break;
                }
            }
            if (!emptySlotFound) {
                int minimum = time[0];
                targetIndex = 0;
                for (int j = 1; j < capacity; j++) {
                    if (time[j] < minimum) {
                        minimum = time[j];
                        targetIndex = j;
                    }
                }
            }

            frames[targetIndex] = currentPage;
            time[targetIndex] = counter;
        }

        cout << "   " << currentPage << "    | ";
        for (int k = 0; k < capacity; k++) {
            if (frames[k] != -1) cout << frames[k] << " ";
            else cout << "- ";
        }
        cout << "| " << (found ? "HIT" : "MISS") << endl;
    }

    cout << "\nTotal Page Faults: " << faults << endl;
    return 0;
}