#include "AppendFile.hpp"
#include <assert.h>
#include <error.h>
#include <string>
#include<cstring>
size_t wangt::AppendFile::write(const char *info, const size_t len)
{
    return fwrite_unlocked(info, 1, len, fp_);
}
wangt::AppendFile::AppendFile(const string &filename) : fp_(fopen(filename.c_str(), "a+")), buffer_(new char[FILEBUFFSIZE]), wittenBytes_(0)
{
    assert(fp_ != nullptr);
    setbuffer(fp_, buffer_.get(), FILEBUFFSIZE);
}

wangt::AppendFile::~AppendFile()
{
    fclose(fp_);
}

void wangt::AppendFile::append(const string &info)
{
    append(info.c_str(), info.size());
}

void wangt::AppendFile::append(const char *info, const size_t len)
{
    size_t n = write(info, len); // //n是已经写了的字节数
    // cout<<buffer_<<endl;
    size_t remain = len - n; ////相减大于0表示未写完
    while (remain > 0)
    {
        size_t x = write(info + n, remain);
        if (x == 0)
        {
            int err = ferror(fp_);
            if (err)
            {
                // fprintf(stderr,"AppendFile::append() failed %s\n",strerror_t1(err));
                fprintf(stderr, "AppendFile::append() failed %s\n", strerror(err));
            }
            break;
        }
        n += x;
        remain = len - n;
    }
    wittenBytes_ += len;
}

void wangt::AppendFile::flush()
{
    //
    fflush(fp_);
}

size_t wangt::AppendFile::wittenBytes() const
{
    return wittenBytes_;
}
