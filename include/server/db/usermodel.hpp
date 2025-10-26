#ifndef USERMPDEL_HPP
#define USERMODEL_HPP
#include "user.hpp"
#include "db.hpp"
using namespace std;
class Usermodel
{
public:
    bool insert(User &user);
    User query(string id);
    // bool insert(User &user)
    // {
    //     string sql = "insert into User (account,password,name)values('" + user.get_user_id() + "','" + user.get_user_password() + "','" + user.get_user_name() + "');";
    //     DB m1;
    //     if (m1.connect())
    //     {
    //         if (m1.update(sql))
    //         {
    //             return true;
    //         }
    //     }
    //     return false;
    // }
    // User query(string id)
    // {
    //     string sql = "select account,name,password from User where account='" + id + "';";
    //     DB m1;
    //     if (m1.connect())
    //     {
    //         MYSQL_RES *res = m1.query(sql);
    //         if (res != nullptr)
    //         {
    //             MYSQL_ROW row = mysql_fetch_row(res);
    //             User user;
    //             user.set_user_id(id);
    //             user.set_user_name(row[1]);
    //             user.set_user_password(row[2]);
    //             return user;
    //         }
    //     }
    //     return User();
    // }
};
#endif