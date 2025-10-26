#include "LogMessage.hpp"

wangt::LogMessage::LogMessage(const wangt::LOG_LEVEL &le, const string &filename, const string &funcname, int line):
header_{},text_{},level_{le}
{
    header_=wangt::Timestamp::Now().toFormattedString()+" "+wangt::GetIndexTostr(level_)+" "+filename+" "+funcname+" "+to_string(line)+" ";

}

wangt::LogMessage::~LogMessage()
{
}

const wangt::LOG_LEVEL &wangt::LogMessage::getlevel() const
{
    return this->level_;
}

const string wangt::LogMessage::toString() const
{
   return header_+text_;
}
