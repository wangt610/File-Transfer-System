#ifndef TIMESTAMP_HPP
#define TIMESTAMP_HPP
#include<stdint.h>//uint64_t
#include<string>
#include<sys/time.h>
#include<ctime>
using namespace std;
namespace wangt{
    class Timestamp{
        private:
        uint64_t micr_;//微秒
        public:
        Timestamp();
        Timestamp(uint64_t ms);
        ~Timestamp();
        void swap(Timestamp &other);
        string toString()const;
        //"123.32z"
        string toFormattedString(bool showmicto=true)const;
        //"2025/10/11 15:29:23"
        //"2025/10/11 15:29:23.32z"
        string toFormattedFile()const;
        //20251011152923.32
        bool valid()const;//确保微秒有效
        uint64_t getmicro()const;
        uint64_t getsecond()const;
        const Timestamp&now();
        operator uint64_t()const;
        static Timestamp Now();//现在时间
        static Timestamp Invalid();
        static const uint32_t KMicPerSec=1000*1000;
    };
    inline time_t diffSecond(const Timestamp &a,const Timestamp &b){
        return a.getsecond()-b.getsecond();
    }
     inline time_t diffMicro(const Timestamp &a,const Timestamp &b){
        return a.getmicro()-b.getmicro();
    }
}
#endif