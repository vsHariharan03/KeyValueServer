#pragma once

#include <unordered_map>
#include <string>
#include <vector>
#include <deque>
#include <memory>

enum class redisType{
    STRING,
    LIST
};

struct redisObject{
    redisType type;
    long long expiry=-1;

    redisObject(redisType t) : type(t) {}
    virtual ~redisObject() = default;
};

struct redisString : public redisObject{
    std::string val;
    redisString(const std::string& val) : val(val) , redisObject(redisType::STRING) {};
};

struct redisList : public redisObject{
    std::deque<std::string> val;
    redisList(const std::string& s) :  val({s}), redisObject(redisType::LIST) {};
};

class Database
{
public:

    void set(const std::string& key,const std::string& value,long long expiry);

    bool get(const std::string& key,std::string& value);

    int rpush(const std::string& key,const std::string& value);

    int lpush(const std::string& key,const std::string& value);

    bool getList(const std::string& key, std::deque<std::string>*& res);

private:

    std::unordered_map<std::string, std::unique_ptr<redisObject>> store;
};