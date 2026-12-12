#include <iostream>
#include <cstring>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>

int main()
{
    int server_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (server_fd < 0) { perror("socket"); return 1; }

    int opt = 1;
    setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));

    sockaddr_in address{};
    address.sin_family = AF_INET;
    address.sin_port = htons(5000);
    address.sin_addr.s_addr = INADDR_ANY;

    if (bind(server_fd, (struct sockaddr*)&address, sizeof(address)) < 0) {
        perror("bind"); return 1;
    }
    if (listen(server_fd, 5) < 0) { perror("listen"); return 1; }

    std::cout << "Waiting for STM32...\n" << std::flush;

    while (true) {                          // <-- accept loop
        int client_fd = accept(server_fd, nullptr, nullptr);
        if (client_fd < 0) { perror("accept"); continue; }

        std::cout << "Client connected\n" << std::flush;

        char buffer[1024];
        while (true) {                      // <-- per-client loop
            ssize_t bytes = recv(client_fd, buffer, sizeof(buffer) - 1, 0);
            if (bytes <= 0) break;          // 0 = peer closed, -1 = error

            buffer[bytes] = '\0';
            while (bytes > 0 && (buffer[bytes-1] == '\n' || buffer[bytes-1] == '\r'))
                buffer[--bytes] = '\0';

            if (strcmp(buffer, "Close") == 0) {
                std::cout << "Close requested\n" << std::flush;
                break;                      // end session only
            }
            std::cout << "STM32 says: " << buffer << '\n' << std::flush;
        }

        close(client_fd);                   // only the client
        std::cout << "Client disconnected\n" << std::flush;
    }

    // unreachable in practice; Ctrl+C ends it
    close(server_fd);
    return 0;
}

