#include "usermodel.hpp"
#include "redis_cache.hpp"

bool Usermodel::insert(User &user)
{
    string sql = "insert into User (account,password,name)values('" + user.get_user_id() + "','" + user.get_user_password() + "','" + user.get_user_name() + "');";
    DB m1;
    static RedisCache cache;
    static bool redis_ready = cache.init();
    if (m1.connect())
    {
        if (m1.update(sql))
        {
            if (redis_ready)
            {
                cache.set_user(user);
            }
            return true;
        }
    }
    return false;
}

User Usermodel::query(string id)
{
    static RedisCache cache;
    static bool redis_ready = cache.init();
    User user;
    if (redis_ready && cache.get_user(id, user))
    {
        return user;
    }

    string sql = "select account,name,password from User where account='" + id + "';";
    DB m1;
    if (m1.connect())
    {
        MYSQL_RES *res = m1.query(sql);
        if (res != nullptr)
        {
            MYSQL_ROW row = mysql_fetch_row(res);
            if (row != nullptr)
            {
                User user;
                user.set_user_id(id);
                if (row[1]) user.set_user_name(row[1]);
                if (row[2]) user.set_user_password(row[2]);
                if (redis_ready)
                {
                    cache.set_user(user);
                }
                return user;
            }
        }
    }
    return User();
}
