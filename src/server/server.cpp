#include "server.hpp"

Server::Server(EventLoop *loop, const InetAddress &listenaddr, const string &nameArg):_loop(loop),_server(loop,listenaddr,nameArg)
{
    _server.setConnectionCallback(std::bind(&Server::onConnection,this,_1));
    _server.setMessageCallback(std::bind(&Server::onMessage,this,_1,_2,_3));
}

void Server::start()
{
    _server.start();
}

void Server::onMessage(const TcpConnectionPtr &conn, Buffer *buff, Timestamp time)
{
    string buffer=buff->retrieveAllAsString();
    cout<<buffer<<endl;
    json js=json::parse(buffer);
    auto  msgHandlerMap=Service::instance()->_msghandler[js["msgid"].get<int>()];
    msgHandlerMap(conn,js,time);
}

void Server::onConnection(const TcpConnectionPtr &conn)
{
     if(!conn->connected()){
      return ;
    }
}

