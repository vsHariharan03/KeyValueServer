#pragma once
#include <command.h>
#include <bits/stdc++.h>

class Parser
{
public:
    Command parse(const std::string& request);

    static std::string toUpperCase(const std::string& request);

private:
    std::string readLine(const std::string& s, int& pos);
};