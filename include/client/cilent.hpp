#ifndef CLIENT_HPP
#define CLIENT_HPP
#include <iostream>
using namespace std;
#include <unordered_map>
#include <arpa/inet.h>
#include <unistd.h>
#include <stdlib.h>
#include <netinet/in.h>
#include <sys/socket.h>
#include <string.h>
#include "json.hpp"
#include <chrono>
#include <ctime>
using json = nlohmann::json;
#include "public.hpp"
#include<fcntl.h>
#include<dirent.h>
#include <sys/stat.h>
#include<queue>
class Client
{
private:
    string m_ip;
    short m_port;
    int m_sockfd;

public:
    Client(string ip, short port);
    ~Client();
    bool sock_init();
    void menu();
    void suss_menu(json &js);
    void Login();
    void Res();
    void Show_File();
    void Dowload_file();
    void Upload_file();
    void rm_files1();
   // void 
};
#endif