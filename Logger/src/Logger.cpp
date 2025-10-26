#include "Logger.hpp"
#include <iostream>
using namespace std;

void wangt::Logger::setOutput(Outputfunc out)
{
   output_ = out;
}

void wangt::Logger::setFlush(Flushfunc flush)
{
   flush_ = flush;
}

wangt::Logger::Logger(const wangt::LOG_LEVEL &le, const string &filename, const string &funcname, const int line) : impl_(le, filename, funcname, line)
{
}

wangt::Logger::~Logger()
{
   impl_ << '\n';
   output_(impl_.toString());
   flush_();
   if (impl_.getlevel() == LOG_LEVEL::FATAL)
   {
      flush_();
      fprintf(stderr, "Process exit \n");
      abort(); //
   }
}

wangt::LogMessage &wangt::Logger::stream()
{
   return impl_;
}

void wangt::Logger::setLogLevel(LOG_LEVEL level)
{
   s_level_ = level;
}

wangt::LOG_LEVEL wangt::Logger::GetLogLevel()
{
   return s_level_;
}

wangt::LOG_LEVEL wangt::initLogLevel()
{
   if (::getenv("WANGT"
                "LOG_TRACE"))
   {
      return wangt::LOG_LEVEL::TRACE;
   }
   else if (::getenv("WANGT"
                     "LOG_DEBUG"))
   {
      return wangt::LOG_LEVEL::DEBUG;
   }
   else
   {
      return wangt::LOG_LEVEL::INFO;
   }
}

void defaultOutput(const string &msg)
{
   size_t n = fwrite(msg.c_str(), 1, msg.size(), stdout);
}

void defaultFlush()
{
   fflush(stdout);
}

wangt::Logger::Outputfunc wangt::Logger::output_ = defaultOutput;
wangt::Logger::Flushfunc wangt::Logger::flush_ = defaultFlush;

wangt::LOG_LEVEL wangt::Logger::s_level_ = initLogLevel();
