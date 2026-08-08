#include <windows.h>
#include <iostream>

int main() {
    HANDLE hPipe;
    char buffer[1024];
    DWORD dwWritten;

    hPipe = CreateNamedPipe(TEXT("\\\\.\\pipe\\pipe"),
                            PIPE_ACCESS_OUTBOUND,
                            PIPE_TYPE_BYTE | PIPE_WAIT,
                            1, 1024, 1024, 0, NULL);

    if (hPipe == INVALID_HANDLE_VALUE) {
        std::cout << "Failed to create pipe." << std::endl;
        return 1;
    }

    std::cout << "Waiting for worker to connect..." << std::endl;
    ConnectNamedPipe(hPipe, NULL);

    const char* data = "Task #1 sfefseghtrhrtyhmrhijroirjhrtijghoiwrtnhughwpeirtjbiortjhpwrithnygpdfjpbvoiedgioqeqebqeh";
    WriteFile(hPipe, data, strlen(data) + 1, &dwWritten, NULL);
    std::cout << "Dispatcher sent: " << data << std::endl;

    CloseHandle(hPipe);
    return 0;
}
