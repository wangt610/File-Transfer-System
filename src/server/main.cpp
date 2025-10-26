#include"server.hpp"
int main(){
    EventLoop loop;
    InetAddress addr("127.0.0.1", 6000);
    Server ser(&loop,addr,"OlineServer");
    ser.start();
    loop.loop();
}