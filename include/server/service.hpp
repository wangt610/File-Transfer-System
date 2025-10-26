#ifndef SERVICE_HPP
#define SERVICE_HPP
#include"server.hpp"
#include<muduo/net/TcpConnection.h>
#include<unordered_map>
#include"usermodel.hpp"
#include<dirent.h>
#include <sys/stat.h>
#include<fcntl.h>
using namespace muduo;
using namespace muduo::net;
using json=nlohmann::json;
using Msghandler=std::function<void(const TcpConnectionPtr&conn,json&js,Timestamp)>;
class Service{
    public:
    static Service* instance();
    Service();
    //Msghandler getMsghandler(int msgid)const;
    void Login(const TcpConnectionPtr&conn,json&js,Timestamp);
    void Resgister(const TcpConnectionPtr&conn,json&js,Timestamp);
    void Show_Files(const TcpConnectionPtr&conn,json&js,Timestamp);
    void Dowload_file(const TcpConnectionPtr&conn,json&js,Timestamp);
    void Upload_file(const TcpConnectionPtr&conn,json&js,Timestamp);
    void recv_data(const TcpConnectionPtr&conn,json&js,Timestamp);
    void rm_files(const TcpConnectionPtr&conn,json&js,Timestamp);
    bool CreateFilePath(const string &id);
    bool DelFilePath(const string &id);
    std::unordered_map<int,Msghandler>_msghandler;
    Usermodel getusermodel()const;
    User _user;
    private:
    Usermodel _usermodel;
    int fd;
};
#endif