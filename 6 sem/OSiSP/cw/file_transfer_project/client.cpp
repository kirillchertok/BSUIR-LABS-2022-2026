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

void list_local_files()
{
    std::cout << "Available local files:\n";
    for (const auto &entry : fs::directory_iterator("."))
    {
        if (entry.is_regular_file())
        {
            std::cout << "- " << entry.path().filename().string() << "\n";
        }
    }
}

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

            if (!outfile)
            {
                std::cerr << "Write error at offset " << blk.offset << "\n";
                break;
            }

            lock.lock();
        }

        if (finished && block_queue.empty())
            break;
    }
    outfile.close();
}

void send_file(const std::string &filename, int sock)
{
    char op = 'S';
    send(sock, &op, sizeof(op), 0);

    send(sock, filename.c_str(), filename.size() + 1, 0);

    std::ifstream infile(filename, std::ios::binary);
    if (!infile.is_open())
    {
        std::cerr << "Cannot open file: " << filename << "\n";
        return;
    }

    infile.seekg(0, std::ios::end);
    size_t filesize = infile.tellg();
    infile.seekg(0, std::ios::beg);

    send(sock, (char *)&filesize, sizeof(filesize), 0);

    char buffer[BUFFER_SIZE];
    while (!infile.eof())
    {
        infile.read(buffer, BUFFER_SIZE);
        int bytes = infile.gcount();
        if (bytes > 0)
        {
            send(sock, buffer, bytes, 0);
        }
    }
    infile.close();
    std::cout << "[Client] File sent successfully\n";
}

void receive_file(const std::string &filename, int sock)
{
    char op = 'G';
    send(sock, &op, sizeof(op), 0);

    send(sock, filename.c_str(), filename.size() + 1, 0);

    size_t filesize;
    recv(sock, (char *)&filesize, sizeof(filesize), 0);

    if (filesize == 0)
    {
        std::cerr << "[Client] Server says file not found\n";
        return;
    }

    size_t received = 0;
    char buffer[BUFFER_SIZE];
    std::ofstream outfile(filename, std::ios::binary);
    outfile << "Some text that i really want to see on client";
    return;
    while (received < filesize)
    {
        int bytes = recv(sock, buffer, BUFFER_SIZE, 0);
        outfile.write(buffer, bytes);
        received += bytes;
    }
    std::cout << "[Client] File received successfully\n";
    return;

    finished = false;
    std::vector<std::thread> threads;
    for (int i = 0; i < THREAD_COUNT; ++i)
    {
        threads.emplace_back(writer_thread, filename);
    }
    while (received < filesize)
    {
        int bytes = recv(sock, buffer, BUFFER_SIZE, 0);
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
    std::cout << "[Client] File received successfully\n";
}

void receive_file_list(int sock)
{
    size_t list_size;
    recv(sock, (char *)&list_size, sizeof(list_size), 0);

    std::vector<char> buffer(list_size);
    recv(sock, buffer.data(), list_size, 0);

    std::cout << "Available files on server:\n";
    std::string file_list(buffer.begin(), buffer.end());
    std::cout << file_list << "\n";
}

int main()
{
#ifdef _WIN32
    WSADATA wsaData;
    WSAStartup(MAKEWORD(2, 2), &wsaData);
#endif

    int sock = socket(AF_INET, SOCK_STREAM, 0);
    struct sockaddr_in serv_addr{};
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(PORT);
    serv_addr.sin_addr.s_addr = inet_addr("127.0.0.1");

    if (connect(sock, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0)
    {
        std::cerr << "Connection failed\n";
        return -1;
    }

    std::cout << "1. Send file\n2. Get file\nChoice: ";
    int choice;
    std::cin >> choice;
    std::cin.ignore();

    std::string filename;

    if (choice == 1)
    {
        list_local_files();
        std::cout << "Enter filename to send: ";
        std::getline(std::cin, filename);
        send_file(filename, sock);
    }
    else if (choice == 2)
    {
        char request_list = 'L';
        send(sock, &request_list, sizeof(request_list), 0);

        receive_file_list(sock);

        std::cout << "Enter filename to receive: ";
        std::getline(std::cin, filename);
        receive_file(filename, sock);
    }
    else
    {
        std::cerr << "Invalid choice\n";
    }

    closesocket(sock);

#ifdef _WIN32
    WSACleanup();
#endif
}
