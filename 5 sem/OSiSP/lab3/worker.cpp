#include <windows.h>
#include <iostream>
#include <string>

std::string xorEncryptDecrypt(const std::string& input, char key) {
    std::string output = input;
    for (size_t i = 0; i < input.size(); ++i) {
        output[i] = input[i] ^ key;
    }
    return output;
}

int main() {
    HANDLE hPipe;
    char buffer[1024];
    DWORD dwRead;

    hPipe = CreateFile(TEXT("\\\\.\\pipe\\pipe"),
                       GENERIC_READ,
                       0,
                       NULL,
                       OPEN_EXISTING,
                       0,
                       NULL);

    if (hPipe == INVALID_HANDLE_VALUE) {
        std::cout << "Failed to connect to pipe." << std::endl;
        return 1;
    }

    ReadFile(hPipe, buffer, sizeof(buffer) - 1, &dwRead, NULL);
    std::string task(buffer);
    std::cout << "Worker received: " << task << std::endl;

    char key = 'K';
    std::string encryptedTask = xorEncryptDecrypt(task, key);
    std::cout << "Encrypted task: " << encryptedTask << std::endl;

    std::string decryptedTask = xorEncryptDecrypt(encryptedTask, key);
    std::cout << "Decrypted task: " << decryptedTask << std::endl;

    CloseHandle(hPipe);
    return 0;
}
