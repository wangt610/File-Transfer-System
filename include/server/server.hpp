#ifndef SERVER_HPP
#define SERVER_HPP
#include<muduo/net/EventLoop.h>
#include<muduo/net/TcpServer.h>
#include<functional>
#include<iostream>
#include"json.hpp"
#include"service.hpp"
#include"public.hpp"
using namespace std;
using namespace muduo;
using namespace muduo::net;
using json=nlohmann::json;
class Server{
    public:
    Server(EventLoop*loop,const InetAddress&listenaddr ,const string& nameArg);
    void start();
    private:
    EventLoop*_loop;
    TcpServer _server;
    void onMessage(const TcpConnectionPtr&conn,Buffer*buff,Timestamp time);
    void onConnection(const TcpConnectionPtr&conn);
};
#endif