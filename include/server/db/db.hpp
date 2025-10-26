#ifndef DB_HPP
#define DB_HPP
#include <mysql/mysql.h>
#include <string.h>
#include <muduo/base/Logging.h>
static std::string server = "127.0.0.1";
static std::string user = "root";
static std::string dbname = "FileApp";
static std::string password = "20050610";
class DB
{
private:
    MYSQL *_conn;

public:
    DB()
    {
        _conn = mysql_init(nullptr);
    }
    bool connect()
    {
        MYSQL *p = mysql_real_connect(_conn, server.c_str(), user.c_str(), password.c_str(), dbname.c_str(), 3306, nullptr, 0);
        if (p == nullptr)
        {
            LOG_INFO << "CONNECT MYSQL ERR";
            return false;
        }
        mysql_query(_conn, "set names gbk");
        LOG_INFO << "connect mysql success";
        mysql_set_character_set(_conn, "utf8mb4");
        return true;
    }
    MYSQL_RES *query(std::string sql)
    {
        if (mysql_query(_conn, sql.c_str()))
        {
            LOG_INFO << __FILE__ << ":" << __LINE__ << ":" << SQLSTATE_LENGTH << "更新失败";
            return nullptr;
        }
        return mysql_use_result(_conn);
    }
    bool update(std::string sql)
    {
        if (mysql_query(_conn, sql.c_str()))
        {
            LOG_INFO << __FILE__ << ":" << __LINE__ << ":" << sql << "更新失败（执行错误）" << mysql_error(_conn);
            ;
            return false;
        }
        int affected = mysql_affected_rows(_conn);
        if (affected == 0)
        {
            LOG_INFO << __FILE__ << ":" << __LINE__ << ":" << sql << "更新成功，但无数据行被修改";
        }
        else
        {
            LOG_INFO << __FILE__ << ":" << __LINE__ << ":" << sql << "更新成功，影响" << affected << "行";
        }
        return true;
    }
    MYSQL*getconnection()const{
        return _conn;
    }
    ~DB()
    {
        mysql_close(_conn);
    }
};
#endif