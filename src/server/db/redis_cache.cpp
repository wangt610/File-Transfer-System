#include "redis_cache.hpp"
#include <iostream>

#ifdef USE_REDIS
#include <hiredis/hiredis.h>
#endif

RedisCache::RedisCache()
#ifdef USE_REDIS
    : _ctx(nullptr)
#endif
{
}

RedisCache::~RedisCache()
{
#ifdef USE_REDIS
    if (_ctx)
    {
        redisContext *c = static_cast<redisContext*>(_ctx);
        redisFree(c);
        _ctx = nullptr;
    }
#endif
}

bool RedisCache::init(const std::string &host, int port)
{
#ifdef USE_REDIS
    redisContext *c = redisConnect(host.c_str(), port);
    if (c == nullptr || c->err)
    {
        if (c)
        {
            std::cerr << "Redis connection error: " << c->errstr << std::endl;
            redisFree(c);
        }
        return false;
    }
    _ctx = c;
    return true;
#else
    return false;
#endif
}

bool RedisCache::get_user(const std::string &id, User &user)
{
#ifdef USE_REDIS
    if (!_ctx) return false;
    redisContext *c = static_cast<redisContext*>(_ctx);
    std::string key = "user:" + id;
    redisReply *reply = static_cast<redisReply*>(redisCommand(c, "HMGET %s name password", key.c_str()));
    if (!reply) return false;
    bool ok = false;
    if (reply->type == REDIS_REPLY_ARRAY && reply->elements == 2)
    {
        redisReply *rname = reply->element[0];
        redisReply *rpass = reply->element[1];
        if (rname && rname->type == REDIS_REPLY_STRING && rpass && rpass->type == REDIS_REPLY_STRING)
        {
            user.set_user_id(id);
            user.set_user_name(std::string(rname->str, rname->len));
            user.set_user_password(std::string(rpass->str, rpass->len));
            ok = true;
        }
    }
    freeReplyObject(reply);
    return ok;
#else
    return false;
#endif
}

bool RedisCache::set_user(const User &user, int ttl)
{
#ifdef USE_REDIS
    if (!_ctx) return false;
    redisContext *c = static_cast<redisContext*>(_ctx);
    std::string key = "user:" + user.get_user_id();
    redisReply *reply = static_cast<redisReply*>(redisCommand(c, "HMSET %s name %b password %b", key.c_str(), user.get_user_name().c_str(), (size_t)user.get_user_name().length(), user.get_user_password().c_str(), (size_t)user.get_user_password().length()));
    if (!reply) return false;
    freeReplyObject(reply);
    reply = static_cast<redisReply*>(redisCommand(c, "EXPIRE %s %d", key.c_str(), ttl));
    if (reply) freeReplyObject(reply);
    return true;
#else
    return false;
#endif
}

bool RedisCache::del_user(const std::string &id)
{
#ifdef USE_REDIS
    if (!_ctx) return false;
    redisContext *c = static_cast<redisContext*>(_ctx);
    std::string key = "user:" + id;
    redisReply *reply = static_cast<redisReply*>(redisCommand(c, "DEL %s", key.c_str()));
    if (!reply) return false;
    freeReplyObject(reply);
    return true;
#else
    return false;
#endif
}
