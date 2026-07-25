#pragma once
#include <command.h>
#include <database.h>
#include <bits/stdc++.h>

class Executor
{
public:
    std::string execute(Command& command,Database& db);
};