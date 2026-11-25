#include "protocol/HTTPbuilder.h"

namespace ProtoHTTP
{
    std::string HTTPbuilder::build(StatusCode status, ContentType type, uint64_t contentLength, bool keepAlive)
    {
        std::string out;
        out += HTTP_VERSION;
        out += " " + std::to_string(status) + " " + reasonPhrase(status) + CRLF;
        out += std::string("Content-Type: ") + contentTypeToString(type) + CRLF;
        out += "Content-Length: " + std::to_string(contentLength) + CRLF;
        out += std::string("Connection: ") + (keepAlive ? "keep-alive" : "close") + CRLF;
        out += CRLF;
        return out;
    }
}
