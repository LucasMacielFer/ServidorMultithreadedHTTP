#include "protocol/HTTPparser.h"
#include <algorithm>
#include <cctype>

namespace ProtoHTTP
{
    static std::string toLower(std::string s)
    {
        std::transform(s.begin(), s.end(), s.begin(),
                       [](unsigned char c) { return std::tolower(c); });
        return s;
    }

    bool HTTPparser::parse(const std::string &text, ParsedRequest &out)
    {
        size_t lineEnd = text.find(CRLF);
        if (lineEnd == std::string::npos || lineEnd > MAX_REQUEST_LINE_SIZE)
            return false;

        std::string line = text.substr(0, lineEnd);
        size_t sp1 = line.find(' ');
        size_t sp2 = line.rfind(' ');
        if (sp1 == std::string::npos || sp1 == sp2)
            return false;

        std::string method = line.substr(0, sp1);
        std::string target = line.substr(sp1 + 1, sp2 - sp1 - 1);
        std::string version = line.substr(sp2 + 1);

        if (method != "GET")
            return false;
        if (target.empty() || target[0] != '/' || target.find("..") != std::string::npos)
            return false;

        target = target.substr(1, target.find_first_of("?#") - 1);
        if (target.empty())
            target = "index.html";

        std::string lower = toLower(target);
        auto endsWith = [&](const std::string &ext)
        {
            return lower.size() >= ext.size() &&
                   lower.compare(lower.size() - ext.size(), ext.size(), ext) == 0;
        };

        if (endsWith(".html") || endsWith(".htm"))
            out.type = ContentType::HTML;
        else if (endsWith(".png"))
            out.type = ContentType::PNG;
        else if (endsWith(".ico"))
            out.type = ContentType::ICO;
        else if (endsWith(".jpg") || endsWith(".jpeg"))
            out.type = ContentType::JPEG;
        else
            out.type = ContentType::UNKNOWN;

        out.path = target;

        out.keepAlive = (version == "HTTP/1.1");
        std::string headers = toLower(text.substr(lineEnd));
        size_t pos = headers.find("\r\nconnection:");
        if (pos != std::string::npos)
        {
            size_t end = headers.find(CRLF, pos + 2);
            std::string value = headers.substr(pos, end - pos);
            if (value.find("close") != std::string::npos)
                out.keepAlive = false;
            else if (value.find("keep-alive") != std::string::npos)
                out.keepAlive = true;
        }

        return true;
    }
}
