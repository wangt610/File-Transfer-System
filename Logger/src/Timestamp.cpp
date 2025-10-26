#include "Timestamp.hpp"
static uint32_t slen=128;
wangt::Timestamp::Timestamp():micr_(0)
{

}

wangt::Timestamp::Timestamp(uint64_t ms):micr_(ms)
{

}

wangt::Timestamp::~Timestamp()
{
}

void wangt::Timestamp::swap(Timestamp &other)
{
    Timestamp a=*this;
    *this=other;
    other=a;
}

string wangt::Timestamp::toString() const
{
   char buff[slen]={};
   time_t sec=micr_/KMicPerSec;
   time_t mic=micr_-KMicPerSec*sec;
    sprintf(buff,"%lu.%luZ",sec,mic);
    return string(buff);
}

string wangt::Timestamp::toFormattedString(bool showmicto) const
{
    char buff[slen]={};
   time_t sec=micr_/KMicPerSec;
   time_t mic=micr_-KMicPerSec*sec;
   struct tm tm_time;
   localtime_r(&sec,&tm_time);
    int pos=sprintf(buff,"%04d/%02d/%02d/%02d:%02d:%02d",
                           tm_time.tm_year+1900,
                        tm_time.tm_mon+1
                    ,tm_time.tm_mday,
                tm_time.tm_hour,
            tm_time.tm_min,
        tm_time.tm_sec);
    if(showmicto){
        sprintf(buff+pos,".%04luZ",mic);
    }
    return string(buff);
}

string wangt::Timestamp::toFormattedFile() const
{
      //20251011152923.32
     char buff[slen]={};
   time_t sec=micr_/KMicPerSec;
   time_t mic=micr_-KMicPerSec*sec;
   struct tm tm_time;
   localtime_r(&sec,&tm_time);
    int pos=sprintf(buff,"%04d%02d%02d%02d%02d%02d.%02lu",
                           tm_time.tm_year+1900,
                        tm_time.tm_mon+1
                    ,tm_time.tm_mday,
                tm_time.tm_hour,
            tm_time.tm_min,
        tm_time.tm_sec,
    mic);
    return string(buff);
}

bool wangt::Timestamp::valid() const
{
    return micr_>0;
}

uint64_t wangt::Timestamp::getmicro() const
{
    return micr_;
}

uint64_t wangt::Timestamp::getsecond() const
{
    return micr_/KMicPerSec;
}

const wangt::Timestamp &wangt::Timestamp::now()
{
    *this=wangt::Timestamp::Now();
    return *this;
}

wangt::Timestamp::operator uint64_t() const
{
    return micr_;
}

wangt::Timestamp wangt::Timestamp::Now()
{
   struct timeval tv;
   ::gettimeofday(&tv,nullptr);
    return Timestamp(tv.tv_sec*KMicPerSec+tv.tv_usec);
}

wangt::Timestamp wangt::Timestamp::Invalid()
{
    return Timestamp(0);
}
