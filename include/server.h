#pragma once

#include <command.h>
#include <database.h>
#include <parser.h>
#include <executor.h>
#include <bits/stdc++.h>

class Server
{
public:

    Server(int port);
    void run();

private:

    int port;
    int server_fd;

    Parser parser;
    Database database;
    Executor executor;

    void clientLoop(int client_fd);
};