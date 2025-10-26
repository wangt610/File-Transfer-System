#ifndef USER_HPP
#define USER_HPP
#include<string>
using namespace std;
class User{
    public:
    User(string password=" ",string name=" ",string id=" "):user_name(name),user_id(id),user_password(password){}
    void set_user_name(string name){this->user_name=name;}
    void set_user_password(string password){this->user_password=password;}
    void set_user_id(string user_id){this->user_id=user_id;}
    string get_user_name()const{return this->user_name;}
    string get_user_password()const{return this->user_password;}
    string get_user_id()const{return this->user_id;}
    private:
    string user_name;
    string user_password;
    string user_id;
};
#endif