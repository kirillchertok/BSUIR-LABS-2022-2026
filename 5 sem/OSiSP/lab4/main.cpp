#include <windows.h>
#include <iostream>
#include <random>
#include <string>

const int NUM_READERS = 10;
const int NUM_WRITERS = 2;
const int NUM_READS = 10;
const int NUM_WRITES = 4;

HANDLE rwMutex;             
HANDLE readCountMutex;      
HANDLE consoleMutex;           
int readCount = 0;          
int waitingWriters = 0;     

void DebugPrint(const char* message) {
    WaitForSingleObject(consoleMutex, INFINITE);
    std::cout << message << std::endl;
    ReleaseMutex(consoleMutex);
}

DWORD WINAPI reader(LPVOID param) {
    int id = (int)(intptr_t)param;

    for (int i = 0; i < NUM_READS; ++i) {
        Sleep(rand() % 1000);

        WaitForSingleObject(readCountMutex, INFINITE);    
        if (waitingWriters > 0) {
            ReleaseMutex(readCountMutex);
            Sleep(100);
            continue;
        }
        readCount++;
        if (readCount == 1) {
            WaitForSingleObject(rwMutex, INFINITE);
        }
        ReleaseMutex(readCountMutex);

        DebugPrint(("Reader " + std::to_string(id) + " is reading.").c_str());
        Sleep(rand() % 1000);

        WaitForSingleObject(readCountMutex, INFINITE); 
        readCount--;
        if (readCount == 0) { 
            ReleaseMutex(rwMutex);   
        }
        ReleaseMutex(readCountMutex);

        Sleep(rand() % 500);
    }
    return 0;
}

DWORD WINAPI writer(LPVOID param) {
    int id = (int)(intptr_t)param;

    for (int i = 0; i < NUM_WRITES; ++i) {
        Sleep(rand() % 1000); 

        DebugPrint(("Writer " + std::to_string(id) + " is waiting to write.").c_str());

        WaitForSingleObject(readCountMutex, INFINITE);
        waitingWriters++;
        ReleaseMutex(readCountMutex);

        WaitForSingleObject(rwMutex, INFINITE);   

        DebugPrint(("Writer " + std::to_string(id) + " is writing.").c_str());
        Sleep(rand() % 1000);

        DebugPrint(("Writer " + std::to_string(id) + " finished writing.").c_str());

        WaitForSingleObject(readCountMutex, INFINITE);
        waitingWriters--;
        ReleaseMutex(readCountMutex);

        ReleaseMutex(rwMutex);  

        Sleep(rand() % 500); 
    }
    return 0;
}

int main() {
    rwMutex = CreateMutex(NULL, FALSE, NULL);
    readCountMutex = CreateMutex(NULL, FALSE, NULL);
    consoleMutex = CreateMutex(NULL, FALSE, NULL);

    if (rwMutex == NULL || readCountMutex == NULL || consoleMutex == NULL) {
        std::cerr << "Failed to create mutexes or events." << std::endl;
        return 1;
    }

    HANDLE threads[NUM_READERS + NUM_WRITERS];
    
    for (int i = 0; i < NUM_WRITERS; ++i) {
        threads[NUM_READERS + i] = CreateThread(NULL, 0, writer, (LPVOID)(intptr_t)i, 0, NULL);
    }

    for (int i = 0; i < NUM_READERS; ++i) {
        threads[i] = CreateThread(NULL, 0, reader, (LPVOID)(intptr_t)i, 0, NULL);
    }


    WaitForMultipleObjects(NUM_READERS + NUM_WRITERS, threads, TRUE, INFINITE);

    for (int i = 0; i < NUM_READERS + NUM_WRITERS; ++i) {
        CloseHandle(threads[i]);
    }

    CloseHandle(rwMutex);
    CloseHandle(readCountMutex);
    CloseHandle(consoleMutex);
}
