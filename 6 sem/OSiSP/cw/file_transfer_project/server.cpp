#include <iostream>
#include <fstream>
#include <thread>
#include <vector>
#include <mutex>
#include <queue>
#include <condition_variable>
#include <cstring>
#include <filesystem>
#include "common.h"

#ifdef _WIN32
#include <winsock2.h>
#pragma comment(lib, "ws2_32.lib")
typedef int socklen_t;
#else
#include <netinet/in.h>
#include <unistd.h>
#include <arpa/inet.h>
#define closesocket close
#endif

namespace fs = std::filesystem;

struct Block
{
    size_t offset;
    std::vector<char> data;
};

std::mutex queue_mutex;
std::condition_variable cv;
std::queue<Block> block_queue;
bool finished = false;

void writer_thread(const std::string &filename)
{
    std::ofstream outfile(filename, std::ios::binary | std::ios::out | std::ios::trunc);
    if (!outfile.is_open())
    {
        std::cerr << "Failed to open file for writing\n";
        return;
    }

    while (true)
    {
        std::unique_lock<std::mutex> lock(queue_mutex);
        cv.wait(lock, []
                { return !block_queue.empty() || finished; });

        while (!block_queue.empty())
        {
            Block blk = block_queue.front();
            block_queue.pop();
            lock.unlock();

            outfile.seekp(blk.offset, std::ios::beg);
            outfile.write(blk.data.data(), blk.data.size());

            lock.lock();
        }

        if (finished && block_queue.empty())
            break;
    }
    outfile.close();
}

void send_file_list(int client_socket)
{
    std::string file_list;
    for (const auto &entry : fs::directory_iterator("."))
    {
        if (entry.is_regular_file())
        {
            file_list += entry.path().filename().string() + "\n";
        }
    }

    size_t list_size = file_list.size();
    send(client_socket, (char *)&list_size, sizeof(list_size), 0);
    send(client_socket, file_list.c_str(), list_size, 0);
}

void handle_client(int client_socket)
{
    char operation;
    recv(client_socket, &operation, sizeof(operation), 0);

    if (operation == 'S')
    {
        // Приём файла от клиента
        char filename[256];
        recv(client_socket, filename, sizeof(filename), 0);

        size_t filesize;
        recv(client_socket, (char *)&filesize, sizeof(filesize), 0);

        std::cout << "[Server] Receiving file: " << filename << " (" << filesize << " bytes)\n";

        finished = false;
        std::vector<std::thread> threads;
        for (int i = 0; i < THREAD_COUNT; ++i)
        {
            threads.emplace_back(writer_thread, filename);
        }

        size_t received = 0;
        char buffer[BUFFER_SIZE];
        while (received < filesize)
        {
            int bytes = recv(client_socket, buffer, BUFFER_SIZE, 0);
            if (bytes <= 0)
                break;

            Block blk;
            blk.offset = received;
            blk.data.assign(buffer, buffer + bytes);

            {
                std::lock_guard<std::mutex> lock(queue_mutex);
                block_queue.push(blk);
            }
            cv.notify_one();
            received += bytes;
        }

        {
            std::lock_guard<std::mutex> lock(queue_mutex);
            finished = true;
        }
        cv.notify_all();

        for (auto &t : threads)
            t.join();
        std::cout << "[Server] File received successfully\n";
    }
    else if (operation == 'G')
    {
        // Отправка файла клиенту
        char filename[256];
        recv(client_socket, filename, sizeof(filename), 0);

        std::ifstream infile(filename, std::ios::binary);
        if (!infile.is_open())
        {
            std::cerr << "[Server] File not found: " << filename << "\n";
            size_t zero = 0;
            send(client_socket, (char *)&zero, sizeof(zero), 0);
            return;
        }

        infile.seekg(0, std::ios::end);
        size_t filesize = infile.tellg();
        infile.seekg(0, std::ios::beg);

        // Отправляем размер файла
        send(client_socket, (char *)&filesize, sizeof(filesize), 0);

        // Буфер для чтения файла
        char buffer[BUFFER_SIZE];
        size_t total_sent = 0;

        while (total_sent < filesize)
        {
            infile.read(buffer, BUFFER_SIZE);
            int bytes_read = infile.gcount();

            if (bytes_read > 0)
            {
                int bytes_sent = send(client_socket, buffer, bytes_read, 0);
                if (bytes_sent <= 0)
                {
                    std::cerr << "[Server] Send error\n";
                    break;
                }
                total_sent += bytes_sent;
            }
            else
            {
                break;
            }
        }

        infile.close();
        std::cout << "[Server] File sent: " << filename << " (" << total_sent << "/" << filesize << " bytes)\n";
    }
    else if (operation == 'L')
    {
        send_file_list(client_socket);
    }
}

int main()
{
#ifdef _WIN32
    WSADATA wsaData;
    WSAStartup(MAKEWORD(2, 2), &wsaData);
#endif

    int server_fd = socket(AF_INET, SOCK_STREAM, 0);
    struct sockaddr_in address{};
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(PORT);

    bind(server_fd, (struct sockaddr *)&address, sizeof(address));
    listen(server_fd, 3);

    std::cout << "[Server] Listening on port " << PORT << "\n";

    while (true)
    {
        socklen_t addrlen = sizeof(address);
        int client_socket = accept(server_fd, (struct sockaddr *)&address, &addrlen);
        if (client_socket >= 0)
        {
            std::cout << "[Server] Client connected\n";
            handle_client(client_socket);
            closesocket(client_socket);
        }
    }

#ifdef _WIN32
    WSACleanup();
#endif
}
