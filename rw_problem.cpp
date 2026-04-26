#include <iostream>
#include <windows.h>
#include <vector>

using namespace std;

HANDLE write_lock;
HANDLE read_lock;
int read_count = 0;
int data_value = 0;

void reader(int id) {
    for (int i = 0; i < 3; i++) {
        Sleep(rand() % 1000);

        WaitForSingleObject(read_lock, INFINITE);
        read_count++;
        if (read_count == 1) {
            WaitForSingleObject(write_lock, INFINITE);
        }
        ReleaseMutex(read_lock);

        printf("Reader %d read value: %d\n", id, data_value);
        printf("Active readers: %d\n", read_count);
        printf("---------------------------\n");

        WaitForSingleObject(read_lock, INFINITE);
        read_count--;
        if (read_count == 0) {
            ReleaseMutex(write_lock);
        }
        ReleaseMutex(read_lock);
    }
}

void writer(int id) {
    for (int i = 0; i < 3; i++) {
        Sleep(rand() % 1000);

        WaitForSingleObject(write_lock, INFINITE);

        data_value++;
        printf("Writer %d wrote value: %d\n", id, data_value);
        printf("---------------------------\n");

        ReleaseMutex(write_lock);
    }
}

int main() {
    write_lock = CreateMutex(NULL, FALSE, NULL);
    read_lock = CreateMutex(NULL, FALSE, NULL);

    vector<HANDLE> threads;

    for (int i = 0; i < 3; i++) {
        threads.push_back(CreateThread(NULL, 0, (LPTHREAD_START_ROUTINE)reader, (void*)(intptr_t)(i + 1), 0, NULL));
    }

    for (int i = 0; i < 3; i++) {
        threads.push_back(CreateThread(NULL, 0, (LPTHREAD_START_ROUTINE)writer, (void*)(intptr_t)(i + 1), 0, NULL));
    }

    WaitForMultipleObjects(threads.size(), threads.data(), TRUE, INFINITE);

    CloseHandle(write_lock);
    CloseHandle(read_lock);

    return 0;
}