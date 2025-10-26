#include <sys/types.h>
#include <unistd.h>
#include "LogFile.hpp"
namespace wangt
{
    // Get ProcessInfo
    // typedef int pid_t;
    // Get the process ID of the calling process.
    // 获取当前进程的ID
    // extern __pid_t getpid (void);
    pid_t pid()
    {
        return ::getpid();
    }
    // extern int gethostname (char *__name, size_t __len)
    // 返回当前机器的标准主机名
    // 返回值：
    // 成功时返回0；否则返回-1。
    const string hostname()
    {
        // HOST_NAME_MAX 64
        // _POSIX_HOST_NAME_MAX 255
        char buf[256] = {0};
        if (::gethostname(buf, sizeof(buf)) == 0)
        {
            buf[sizeof(buf) - 1] = '\0';
            return buf;
        }
        else
        {
            return "unknownhost";
        }
    }
    // getLogFileName根据调用者提供的基础名，以及当前时间，得到一个全新的、唯一的log文件名。
    // 或许叫nextLogFileName更合适。
    string LogFile::getLogFileName(const string &basename, const Timestamp& now) // static func
    {
        string filename;
        filename.reserve(basename.size() + 64);
        filename = basename;
        // char timebuf[32];
        // struct tm tm;
        //*now = time(nullptr);
        // gmtime_r(now,&tm); // FIXME: localtime_r; gmtime_r获取的是gmt时区时间，localtime_r获取的是本地时间。
        // localtime_r(now,&tm);
        // strftime(timebuf,sizeof(timebuf),".%Y%m%d - %H%M%S.",&tm);
        // filename += timebuf;
        // filename += now.toFormattedString();
        // filename += wangt::hostname();
        // char pidbuf[32];
        // snprintf(pidbuf, sizeof(pidbuf), "%d", wangt::pid());
        // filename += pidbuf;
        filename += ".log";
        return filename;
    }
    // 当日志文件接近指定的滚动限值（rollSize）时，需要换一个新文件写数据，
    // 便于后续归档、查看。调用LogFile::rollFile()可以实现文件滚动。
    // 滚动日志文件操作的关键是：1）取得新log文件名，文件名全局唯一；
    // 2）创建并打开一个新log文件，用指向LogFile对象的unique_ptr指针file_表示。

    // 异常处理：
    // 滚动操作会新建一个文件，而为避免频繁创建新文件，rollFile会确保上次滚动时间到现在如果不到1秒，就不会滚动。
    // 注意：是否滚动日志文件的条件判断，并不在rollFile，而是在写数据到log文件的LogFile::append_unlocked()中，
    // 因为写新数据的时候，是判断当前log文件大小是否足够大的最合适时机。而rollFile只用专门负责如何滚动log文件即可。
    bool LogFile::rollFile()
    {
        // time_t now = 0;
        Timestamp now(Timestamp::Now());
        string filename = getLogFileName(basename_, now);
        // 注意，这里先除KRollPerSeconds然后乘KPollPerSeconds表示对齐值KRollPerSeconds的整数倍，
        // 也就是事件调整到当天零点(/除法会引发取整)
        time_t start = (now.getsecond()/ kRollPerSeconds_) *
                       kRollPerSeconds_;
        if (now.getsecond() > lastRoll_)
        {
            lastRoll_ = now.getsecond();
            lastFlush_ = now.getsecond();
            startOfPeriod_ = start;
            cout << filename << endl;
            file_.reset(new wangt::AppendFile(filename));
            return true;
        }
        return false;
    }
    // 写日志文件操作
    // LogFile提供了2个接口，用于向当前日志文件file_写入数据。
    // append本质上是通过append_unlocked完成对日志文件写操作，但多了线程安全。
    // 用户只需调用第一个接口即可，append会根据线程安全需求，自行判断是否需要加上；
    // 第二个是private接口。
    // append如何根据需要选择是否线程安全地调用append_unlocked？
    // 可以根据mutex_是否为空。因为构造时，根据用户传入的threadSafe实参，决定了mutex_是否为空。
    void LogFile::append(const char *info, const int len)
    {
        if (mutex_)
        {
            ////MutexLockGuard lock(*mutex_);
            std::unique_lock<std::mutex> _lock(*mutex_);
            append_unlocked(info, len);
        }
        else
        {
            append_unlocked(info, len);
        }
    }
    void LogFile::append(const std::string &info)
    {
        append(info.c_str(), info.size());
    }
    // append_unlocked 会先将log消息写入file_文件，之后再判断是否需要滚动日志文件；
    // 如果不滚动，就根据append_unlocked的调用次数和时间，确保
    //  1）一个log文件超时（默认1天），就创建一个新的；
    // 2）flush文件操作，不会频繁执行（默认间隔3秒）。
    // void append_unlocked(const char* logline, int len);
    void LogFile::append_unlocked(const char *logline, const int len)
    {
        file_->append(logline, len);
        if (file_->wittenBytes() > rollSize_)
        {
            rollFile();
        }
        else
        {
            ++count_;
            if (count_ >= checkEveryN_)
            {
                count_ = 0;
                time_t now = ::time(NULL);
                time_t thisPeriod_ = now / kRollPerSeconds_ *
                                     kRollPerSeconds_;
                if (thisPeriod_ != startOfPeriod_)
                {
                    rollFile();
                }
                else if (now - lastFlush_ > flushInterval_)
                {
                    lastFlush_ = now;
                    file_->flush();
                }
            }
        }
    }
    // flush日志文件
    // flush操作往往与write文件操作配套。
    // LogFile::flush实际上是通过AppendFile::flush()，完成对日志文件的冲刷。
    // 与LogFile::append()类似，flush也能通过mutex_指针是否为空，自动选择线程安全版本，还是非线程安全版本。
    void LogFile::flush()
    {
        if (mutex_)
        {
            // MutexLockGuard lock(*mutex_);
            std::unique_lock<std::mutex> _lock(*mutex_);
            file_->flush();
        }
        else
        {
            file_->flush();
        }
    }
    LogFile::LogFile(const string &basename, size_t rollSize, bool threadSafe, int flushInterval, int checkEveryN)
        : basename_(basename),                        // 基础文件名, 用于新log文件命名
          rollSize_(rollSize),                        // 滚动文件大小
          flushInterval_(flushInterval),              // 冲刷时间限值, 默认3 (秒)
          checkEveryN_(checkEveryN),                  // 写数据次数限值, 默认1024
          count_(0),                                  // 写数据次数计数, 超过限值checkEveryN_时清除, 然后重新计数
          mutex_(threadSafe ? new mutex{} : nullptr), // 互斥锁指针, 根据是否需要线程安全来初始化
          startOfPeriod_(0),                          // 本次写log周期的起始时间(秒)
          lastRoll_(0),                               // 上次roll日志文件时间(秒)
          lastFlush_(0)                               // 上次flush日志文件时间(秒)
    {
        // assert(basename.find('/') == string::npos);
        rollFile();
    }
    LogFile::~LogFile() {}
}