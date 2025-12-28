#ifndef REDIS_CACHE_HPP
#define REDIS_CACHE_HPP
#include "user.hpp"
#include <string>

class RedisCache {
public:
    RedisCache();
    ~RedisCache();
    bool init(const std::string &host = "127.0.0.1", int port = 6379);
    bool get_user(const std::string &id, User &user);
    bool set_user(const User &user, int ttl = 300);
    bool del_user(const std::string &id);
private:
#ifdef USE_REDIS
    void* _ctx; // opaque pointer to redisContext
#endif
};

#endif
