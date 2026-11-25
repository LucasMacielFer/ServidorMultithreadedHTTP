#pragma once
#include <cstdint>
#include <string>
#include "protocol/protoHTTP.h"

namespace ProtoHTTP
{
    class HTTPbuilder
    {
    public:
        static std::string build(StatusCode status, ContentType type, uint64_t contentLength, bool keepAlive);
    };
}
