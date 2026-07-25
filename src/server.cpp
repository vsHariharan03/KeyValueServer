#include "server.h"
#include <iostream>
#include <unistd.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <thread>
#include <cstring>

Server::Server(int port) : port(port), server_fd(-1) {}

void Server::clientLoop(int client_fd) {
    char buffer[1024];

    while (true) {
        
        int bytes_received = recv(client_fd, buffer, sizeof(buffer) - 1, 0);
        if (bytes_received <= 0) {
            break;
        }

        buffer[bytes_received] = '\0';
        std::cout << "Received:\n" << buffer << '\n';


        Command cmd = parser.parse(buffer);
        std::string response = executor.execute(cmd, database);
        cmd.args.clear();

        send(client_fd, response.c_str(), response.size(), 0);
    }
    close(client_fd);
}

void Server::run() {
    std::cout << std::unitbuf;
    std::cerr << std::unitbuf;

    server_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (server_fd < 0) {
        std::cerr << "Failed to create server socket\n";
        return;
    }

    int reuse = 1;
    if (setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &reuse, sizeof(reuse)) < 0) {
        std::cerr << "setsockopt failed\n";
        return;
    }

    struct sockaddr_in server_addr;
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(port);

    if (bind(server_fd, (struct sockaddr*)&server_addr, sizeof(server_addr)) != 0) {
        std::cerr << "Failed to bind to port " << port << "\n";
        return;
    }

    int connection_backlog = 5;
    if (listen(server_fd, connection_backlog) != 0) {
        std::cerr << "listen failed\n";
        return;
    }

    struct sockaddr_in client_addr;
    socklen_t client_addr_len = sizeof(client_addr);
    std::cout << "Waiting for a client to connect on port " << port << "...\n";

    while (true) {
        int client_fd = accept(server_fd, (struct sockaddr*)&client_addr, &client_addr_len);
        if (client_fd < 0) {
            continue;
        }
        std::cout << "Client connected\n";

        std::thread t(&Server::clientLoop, this, client_fd);
        t.detach();
    }

    close(server_fd);
}