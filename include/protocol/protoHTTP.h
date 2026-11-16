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
        OCTET_STREAM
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
        default:
            return "application/octet-stream";
        }
    }

    
    enum StatusCode : uint16_t
    {
        OK = 200,

        BAD_REQUEST = 400,
        FORBIDDEN = 403,
        METHOD_NOT_ALLOWED = 405,
        REQUEST_TIMEOUT = 408,
        LENGTH_REQUIRED = 411,
        URI_TOO_LONG = 414,
        UNSUPPORTED_MEDIA_TYPE = 415,
        REQUEST_HEADER_FIELDS_TOO_LARGE = 431,

        INTERNAL_SERVER_ERROR = 500,
        NOT_IMPLEMENTED = 501,
        HTTP_VERSION_NOT_SUPPORTED = 505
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
        case METHOD_NOT_ALLOWED:
            return "Method Not Allowed";
        case REQUEST_TIMEOUT:
            return "Request Timeout";
        case LENGTH_REQUIRED:
            return "Length Required";
        case URI_TOO_LONG:
            return "URI Too Long";
        case UNSUPPORTED_MEDIA_TYPE:
            return "Unsupported Media Type";
        case REQUEST_HEADER_FIELDS_TOO_LARGE:
            return "Request Header Fields Too Large";
        case INTERNAL_SERVER_ERROR:
            return "Internal Server Error";
        case NOT_IMPLEMENTED:
            return "Not Implemented";
        case HTTP_VERSION_NOT_SUPPORTED:
            return "HTTP Version Not Supported";
        default:
            return "";
        }
    }

    enum class ParseError : uint8_t
    {
        NONE,
        MALFORMED_REQUEST_LINE,
        MALFORMED_HEADER,
        REQUEST_LINE_TOO_LONG,
        HEADERS_TOO_LARGE,
        UNSUPPORTED_VERSION,
        UNSUPPORTED_METHOD,
        INCOMPLETE
    };

    inline StatusCode toStatusCode(ParseError err)
    {
        switch (err)
        {
        case ParseError::NONE:
            return OK;
        case ParseError::REQUEST_LINE_TOO_LONG:
            return URI_TOO_LONG;
        case ParseError::HEADERS_TOO_LARGE:
            return REQUEST_HEADER_FIELDS_TOO_LARGE;
        case ParseError::UNSUPPORTED_VERSION:
            return HTTP_VERSION_NOT_SUPPORTED;
        case ParseError::UNSUPPORTED_METHOD:
            return NOT_IMPLEMENTED;
        default:
            return BAD_REQUEST;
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
