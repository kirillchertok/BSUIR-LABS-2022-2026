#include <iostream>
#include <cstring>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define SERVER_IP "127.0.0.1"
#define PORT 8080
#define BUFFER_SIZE 1024

int main()
{
    int sock;
    struct sockaddr_in serv_addr;
    char buffer[BUFFER_SIZE] = {0};

    if ((sock = socket(AF_INET, SOCK_STREAM, 0)) < 0)
    {
        std::cout << "Socket creation error\n";
        return -1;
    }

    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(PORT);

    if (inet_pton(AF_INET, SERVER_IP, &serv_addr.sin_addr) <= 0)
    {
        std::cout << "Invalid server address\n";
        close(sock);
        return -1;
    }

    if (connect(sock, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0)
    {
        std::cout << "Connection server error\n";
        close(sock);
        return -1;
    }

    std::cout << "Connected to the server " << SERVER_IP << ":" << PORT << "\n";

    while (true)
    {
        std::string message;
        std::cout << "Enter message or `q` to close connection: ";
        std::getline(std::cin, message);
        if (message == "q" || message == "Q")
        {
            std::cout << "Closing connection...\n";
            break;
        }

        if (send(sock, message.c_str(), message.size(), 0) < 0)
        {
            std::cout << "Error sending data\n";
            break;
        }
        std::cout << "Message sent\n";

        memset(buffer, 0, BUFFER_SIZE);

        int bytes_received = recv(sock, buffer, BUFFER_SIZE - 1, 0);
        if (bytes_received > 0)
        {
            buffer[bytes_received] = '\0';
            std::cout << "Server response: " << buffer << "\n";
        }
        else if (bytes_received == 0)
        {
            std::cout << "Server closed the connection\n";
            break;
        }
        else
        {
            std::cout << "Fetching response error\n";
            break;
        }
    }

    close(sock);
    return 0;
}