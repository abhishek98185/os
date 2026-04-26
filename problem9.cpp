#include <iostream>
#include <vector>

using namespace std;

int main() {
    int n, capacity, pageFaults = 0;

    cout << "Enter number of pages: ";
    cin >> n;

    vector<int> pages(n);
    cout << "Enter the page reference string: ";
    for (int i = 0; i < n; i++) {
        cin >> pages[i];
    }

    cout << "Enter number of frames: ";
    cin >> capacity;

    vector<int> frames(capacity, -1);
    int pointer = 0; 

    cout << "\nRef String | Frames | Status\n";
    cout << "------------------------------\n";

    for (int i = 0; i < n; i++) {
        int currentPage = pages[i];
        bool isHit = false;

        for (int j = 0; j < capacity; j++) {
            if (frames[j] == currentPage) {
                isHit = true;
                break;
            }
        }

        if (!isHit) {
            frames[pointer] = currentPage;
            pointer = (pointer + 1) % capacity; // Circular increment
            pageFaults++;
        }
        cout << "    " << currentPage << "     | ";
        for (int j = 0; j < capacity; j++) {
            if (frames[j] != -1) cout << frames[j] << " ";
            else cout << "- ";
        }
        cout << "| " << (isHit ? "Hit" : "Miss") << endl;
    }

    cout << "\nTotal Page Faults: " << pageFaults << endl;
    cout << "Total Page Hits: " << n - pageFaults << endl;

    return 0;
}