#pragma once
#include <string>
#include "protocol/protoHTTP.h"

namespace ProtoHTTP
{
    struct ParsedRequest
    {
        std::string path;                                  
        ContentType type = ContentType::UNKNOWN;      
        bool keepAlive = false;                            
    };

    class HTTPparser
    {
    public:
        static bool parse(const std::string &text, ParsedRequest &out);
    };
}
