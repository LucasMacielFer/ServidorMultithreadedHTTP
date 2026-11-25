#pragma once
#include <cstdint>
#include <map>
#include <string>
#include <vector>

#define SERVER_PORT_IPV4 2005
#define SERVER_PORT_IPV6 2026

namespace ProtoHTTP
{
    constexpr const char *HTTP_VERSION = "HTTP/1.1";
    constexpr const char *CRLF = "\r\n";

    constexpr size_t MAX_HEADER_SIZE = 8192;
    constexpr size_t MAX_REQUEST_LINE_SIZE = 2048;

    enum class Method : uint8_t
    {
        GET,
        HEAD,
        UNKNOWN
    };

    enum class ContentType : uint8_t
    {
        HTML,
        JPEG,
        PNG,
        ICO,
        UNKNOWN
    };

    inline const char *contentTypeToString(ContentType type)
    {
        switch (type)
        {
        case ContentType::HTML:
            return "text/html; charset=utf-8";
        case ContentType::JPEG:
            return "image/jpeg";
        case ContentType::PNG:
            return "image/png";
        case ContentType::ICO:
            return "image/x-icon";
        default:
            return "application/octet-stream";
        }
    }

    enum StatusCode : uint16_t
    {
        OK = 200,

        BAD_REQUEST = 400,
        FORBIDDEN = 403,
        NOT_FOUND = 404,
        REQUEST_HEADER_FIELDS_TOO_LARGE = 431
    };

    inline const char *reasonPhrase(StatusCode code)
    {
        switch (code)
        {
        case OK:
            return "OK";
        case BAD_REQUEST:
            return "Bad Request";
        case FORBIDDEN:
            return "Forbidden";
        case NOT_FOUND:
            return "Not Found";
        case REQUEST_HEADER_FIELDS_TOO_LARGE:
            return "Request Header Fields Too Large";
        default:
            return "";
        }
    }

    using Headers = std::map<std::string, std::string>;

    struct Request
    {
        Method method = Method::UNKNOWN;
        std::string target;                  
        std::string version = HTTP_VERSION;
        Headers headers;                     
        std::vector<uint8_t> body;           
    };

    struct Response
    {
        StatusCode status = OK;
        std::string version = HTTP_VERSION;
        Headers headers;
        std::vector<uint8_t> body;
    };
}
