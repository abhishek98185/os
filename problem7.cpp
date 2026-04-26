#include <iostream>
#include <vector>

using namespace std;

class BankersAlgorithm {
    int n, m; 
    vector<vector<int>> alloc;
    vector<vector<int>> max_mat;
    vector<vector<int>> need;
    vector<int> avail;

public:
    void input() {
        cout << "Enter number of processes: ";
        cin >> n;
        cout << "Enter number of resource types: ";
        cin >> m;

        alloc.resize(n, vector<int>(m));
        max_mat.resize(n, vector<int>(m));
        need.resize(n, vector<int>(m));
        avail.resize(m);

        cout << "Enter Allocation Matrix:" << endl;
        for (int i = 0; i < n; i++)
            for (int j = 0; j < m; j++)
                cin >> alloc[i][j];

        cout << "Enter Max Matrix:" << endl;
        for (int i = 0; i < n; i++)
            for (int j = 0; j < m; j++)
                cin >> max_mat[i][j];

        cout << "Enter Available Resources:" << endl;
        for (int i = 0; i < m; i++)
            cin >> avail[i];

        for (int i = 0; i < n; i++)
            for (int j = 0; j < m; j++)
                need[i][j] = max_mat[i][j] - alloc[i][j];
    }

    void checkSafeState() {
        vector<int> finish(n, 0);
        vector<int> safeSeq(n);
        vector<int> work = avail;
        int count = 0;

        while (count < n) {
            bool found = false;
            for (int p = 0; p < n; p++) {
                if (finish[p] == 0) {
                    int j;
                    for (j = 0; j < m; j++) {
                        if (need[p][j] > work[j])
                            break;
                    }
                    if (j == m) {
                        for (int k = 0; k < m; k++)
                            work[k] += alloc[p][k];
                        
                        safeSeq[count++] = p;
                        finish[p] = 1;
                        found = true;
                    }
                }
            }

            if (!found) {
                cout << "\nSystem is NOT in a safe state (Deadlock potential).";
                return;
            }
        }

        cout << "\nSystem is in a SAFE state.\nSafe Sequence: ";
        for (int i = 0; i < n; i++) {
            cout << "P" << safeSeq[i] << (i == n - 1 ? "" : " -> ");
        }
        cout << endl;
    }
};

int main() {
    BankersAlgorithm solver;
    solver.input();
    solver.checkSafeState();
    return 0;
}