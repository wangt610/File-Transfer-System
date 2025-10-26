#ifndef LOGCOMMON_HPP
#define LOGCOMMON_HPP
#include<string>
#include<map>
namespace wangt{
enum class LOG_LEVEL{
    TRACE=0,
    DEBUG,
    INFO,
    WARN,
    ERROR,
    FATAL,
    SYSERR,
    SYSFATAL,
    NUM_LOG_LEVELS
};
    static const std::map<int,std::string> IndexTostr={
    {0,"TRACE"},
    {1,"DEBUG"},
    {2,"INFO"},
    {3,"WARN"},
    {4,"ERROR"},
    {5,"FATAL"},
    {6,"SYSERR"},
    {7,"SYSFATAL"},
    {8,"NUM_LOG_LEVELS"}
    };
    static const std::string GetIndexTostr(LOG_LEVEL &le){
        std::string str="NOT TYPE";
        switch (le)
        {
        case LOG_LEVEL::TRACE:
            str="TRACE";
            break;
        case LOG_LEVEL::DEBUG:
            str="DEBUG";
            break;
        case LOG_LEVEL::INFO:
            str="INFO";
            break;
        case LOG_LEVEL::WARN:
            str="WARN";
            break;
        case LOG_LEVEL::ERROR:
            str="ERROR";
            break;
        case LOG_LEVEL::FATAL:
            str="FATAL";
            break;
        case LOG_LEVEL::NUM_LOG_LEVELS:
            str="NUM_LOG_LEVELS";
            break;
        case LOG_LEVEL::SYSERR:
            str="SYSERR";
            break;
        case LOG_LEVEL::SYSFATAL:
            str="SYSFATAL";
            break;
        default:
            break;
        }
        return str;
    }
}
#endif