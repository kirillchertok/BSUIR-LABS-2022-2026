#include <iostream>
#include <cstring>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080

void start_server(bool use_protection, size_t buffer_size)
{
    int server_fd, new_socket;
    struct sockaddr_in address;
    int addrlen = sizeof(address);

    char *buffer = new char[buffer_size + 1];
    const char *response_ok = "Data fetched successfully.\n";
    const char *response_error = "Error: fetching data is too large!\n";

    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) == 0)
    {
        std::cout << "Socket creation error\n";
        delete[] buffer;
        return;
    }

    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(PORT);

    if (bind(server_fd, (struct sockaddr *)&address, sizeof(address)) < 0)
    {
        std::cout << "Socket binding error\n";
        close(server_fd);
        delete[] buffer;
        return;
    }

    if (listen(server_fd, 3) < 0)
    {
        std::cout << "Socket listening error\n";
        close(server_fd);
        delete[] buffer;
        return;
    }

    std::cout << "Server is running on port " << PORT << "\n";
    std::cout << "Protection: " << (use_protection ? "ENABLED" : "DISABLED") << "\n";

    while (true)
    {
        if ((new_socket = accept(server_fd, (struct sockaddr *)&address, (socklen_t *)&addrlen)) < 0)
        {
            std::cout << "Error accepting client\n";
            continue;
        }

        std::cout << "Client connected\n";

        while (true)
        {
            ssize_t bytes_read = read(new_socket, buffer, buffer_size + 100);

            if (bytes_read > 0)
            {
                if (use_protection && bytes_read >= buffer_size + 1)
                {
                    std::cout << "Error: Message exceeds buffer size.\n";
                    write(new_socket, response_error, strlen(response_error));
                    continue;
                }
                buffer[bytes_read] = '\0';
                std::cout << "Data: " << buffer << "\n";

                write(new_socket, response_ok, strlen(response_ok));
            }
            else if (bytes_read == 0)
            {
                std::cout << "Client disconnected\n";
                break;
            }
            else
            {
                std::cout << "Reading data error\n";
                break;
            }
        }

        close(new_socket);
    }

    close(server_fd);
    delete[] buffer;
}

int main(int argc, char *argv[])
{
    if (argc < 3)
    {
        std::cout << "Usage: " << argv[0] << " <use_protection> <buffer_size>\n";
        std::cout << "  use_protection: 1 (enable) or 0 (disable)\n";
        std::cout << "  buffer_size: size of the buffer in bytes (e.g., 1024)\n";
        return 1;
    }

    bool use_protection = std::stoi(argv[1]) != 0;
    size_t buffer_size = std::stoul(argv[2]);

    if (buffer_size <= 0 || buffer_size > 1024 * 1024)
    {
        std::cout << "Invalid buffer size. Please enter a value between 1 and 1 MB.\n";
        return 1;
    }

    start_server(use_protection, buffer_size);

    return 0;
}