#include <iostream>
#include <cstring>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>

int main()
{
    int server_fd = socket(AF_INET, SOCK_STREAM, 0);

    sockaddr_in address{};

    address.sin_family = AF_INET;
    address.sin_port = htons(5000);
    address.sin_addr.s_addr = INADDR_ANY;

    bind(server_fd,
         (struct sockaddr*)&address,
         sizeof(address));

    listen(server_fd, 1);

    std::cout << "Waiting for STM32...\n";

    int client_fd = accept(server_fd, nullptr, nullptr);

    char buffer[1024] = {};

    int bytes = recv(client_fd, buffer, sizeof(buffer) - 1, 0);

    if (bytes > 0)
        std::cout << "STM32 says: " << buffer << '\n';

    close(client_fd);
    close(server_fd);

    return 0;
}
