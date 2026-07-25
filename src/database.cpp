#include "database.h"
#include <chrono>
#include <memory.h>
#include <string>
#include <vector>
#include <deque>
void Database::set(const std::string& key, const std::string& value, long long expiry) {

    auto s=std::make_unique<redisString>(value);
    s->expiry=expiry;

    store[key]=std::move(s);
}

bool Database::get(const std::string& key, std::string& value) {
    auto it = store.find(key);
    if (it == store.end()) {
        return false;
    }

    long long now = std::chrono::duration_cast<std::chrono::milliseconds>(
        std::chrono::system_clock::now().time_since_epoch()
    ).count();

    if (it->second->expiry != -1 && it->second->expiry <= now) {
        store.erase(it);
        return false;
    }

    if(it->second->type==redisType::STRING){
        redisString* s=static_cast<redisString*>(it->second.get());
        value = s->val;
        return true;
    }
    
    return false;
}

bool Database::getList(const std::string& key, std::deque<std::string>*& res){

    auto it=store.find(key);

    if(it==store.end()) return false;

    auto v=static_cast<redisList*>(it->second.get());

    res=&v->val;

    return true;

}

int Database::rpush(const std::string& key,const std::string& value) {

    auto it = store.find(key);
    if (it == store.end()) {
        store[key]=std::make_unique<redisList>(value);
        return 1;
    }
    
    
    auto p = static_cast<redisList*>(it->second.get());

    if(p->type==redisType::LIST){
        p->val.push_back(value);
        return p->val.size();
    }

    return -1;

}

int Database::lpush(const std::string& key,const std::string& value) {

    auto it = store.find(key);
    if (it == store.end()) {
        store[key]=std::make_unique<redisList>(value);
        return 1;
    }
    
    
    auto p = static_cast<redisList*>(it->second.get());

    if(p->type==redisType::LIST){
        p->val.push_front(value);
        return p->val.size();
    }

    return -1;

}


