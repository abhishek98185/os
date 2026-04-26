#include <iostream>
#include <windows.h>
#include <process.h>

using namespace std;

const int total = 6;
CRITICAL_SECTION sticks[total];

void eating_task(void* arg) {
    int id = *(int*)arg;
    int left = id;
    int right = (id + 1) % total;

    cout << "Philosopher " << id + 1 << " is reading.." << endl;

  
    if (id == 0) {
        EnterCriticalSection(&sticks[right]);
        EnterCriticalSection(&sticks[left]);
    } else {
        EnterCriticalSection(&sticks[left]);
        EnterCriticalSection(&sticks[right]);
    }

    cout << "Philosopher " << id + 1 << " is eating" << endl;
    Sleep(1500); // Windows sleep in milliseconds

    cout << "Philosopher " << id + 1 << " has finished eating" << endl;

    LeaveCriticalSection(&sticks[left]);
    LeaveCriticalSection(&sticks[right]);
    
    _endthread();
}

int main() {
    HANDLE workers[total];
    int ids[total];

    for (int i = 0; i < total; i++) {
        InitializeCriticalSection(&sticks[i]);
    }

    for (int i = 0; i < total; i++) {
        ids[i] = i;
        workers[i] = (HANDLE)_beginthread(eating_task, 0, &ids[i]);
    }

    WaitForMultipleObjects(total, workers, TRUE, INFINITE);

    for (int i = 0; i < total; i++) {
        DeleteCriticalSection(&sticks[i]);
    }

    return 0;
}