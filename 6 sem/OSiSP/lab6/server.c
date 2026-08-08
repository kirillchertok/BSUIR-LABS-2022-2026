#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/select.h>

#define PORT 8080
#define MAX_CLIENTS 10

int main() {
    int serverSocket, clientSockets[MAX_CLIENTS];
    struct sockaddr_in serverAddr, clientAddr;
    socklen_t clientAddrLen = sizeof(clientAddr);
    char buffer[1024];
    fd_set readfds;
    int maxSocket, activity, i, newSocket;

    for (i = 0; i < MAX_CLIENTS; i++) {
        clientSockets[i] = 0;
    }

    serverSocket = socket(AF_INET, SOCK_STREAM, 0);
    if (serverSocket == -1) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }

    serverAddr.sin_family = AF_INET;
    serverAddr.sin_addr.s_addr = INADDR_ANY;
    serverAddr.sin_port = htons(PORT);

    if (bind(serverSocket, (struct sockaddr*)&serverAddr, sizeof(serverAddr)) == -1) {
        perror("Bind failed");
        close(serverSocket);
        exit(EXIT_FAILURE);
    }

    if (listen(serverSocket, 5) == -1) {
        perror("Listen failed");
        close(serverSocket);
        exit(EXIT_FAILURE);
    }

    printf("Server is listening on port %d...\n", PORT);

    while (1) {
        FD_ZERO(&readfds);

        FD_SET(serverSocket, &readfds);
        maxSocket = serverSocket;

        for (i = 0; i < MAX_CLIENTS; i++) {
            if (clientSockets[i] > 0) {
                FD_SET(clientSockets[i], &readfds);
            }
            if (clientSockets[i] > maxSocket) {
                maxSocket = clientSockets[i];
            }
        }

        activity = select(maxSocket + 1, &readfds, NULL, NULL, NULL);
        if (activity < 0) {
            perror("Select error");
            continue;
        }

        if (FD_ISSET(serverSocket, &readfds)) {
            newSocket = accept(serverSocket, (struct sockaddr*)&clientAddr, &clientAddrLen);
            if (newSocket == -1) {
                perror("Accept failed");
                continue;
            }

            printf("New client connected, socket fd: %d\n", newSocket);

            for (i = 0; i < MAX_CLIENTS; i++) {
                if (clientSockets[i] == 0) {
                    clientSockets[i] = newSocket;
                    break;
                }
            }
        }

        for (i = 0; i < MAX_CLIENTS; i++) {
            if (clientSockets[i] > 0 && FD_ISSET(clientSockets[i], &readfds)) {
                memset(buffer, 0, sizeof(buffer));
                int bytesReceived = recv(clientSockets[i], buffer, sizeof(buffer), 0);
                if (bytesReceived <= 0) {
                    printf("Client disconnected, socket fd: %d\n", clientSockets[i]);
                    close(clientSockets[i]);
                    clientSockets[i] = 0;
                } else {
                    printf("Received from client %d: %s\n", clientSockets[i], buffer);

                    for (int j = 0; j < MAX_CLIENTS; j++) {
                        if (clientSockets[j] > 0 && clientSockets[j] != clientSockets[i]) {
                            send(clientSockets[j], buffer, strlen(buffer), 0);
                        }
                    }

                    if (strcmp(buffer, "e") == 0) {
                        printf("Disconnecting client %d...\n", clientSockets[i]);
                        close(clientSockets[i]);
                        clientSockets[i] = 0;
                    }
                }
            }
        }
    }

				close(serverSocket);

			 return 0;
}