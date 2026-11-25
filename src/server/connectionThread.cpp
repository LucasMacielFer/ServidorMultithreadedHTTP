#include "server/connectionThread.h"
#include "network/endpointUtils.h"
#include "server/server.h"
#include <chrono>

namespace Server
{
    namespace
    {
        constexpr size_t FILE_CHUNK_SIZE = 8 * 1024;
    }

    ConnectionThread::ConnectionThread(bool ipv6, Server& server) :
        socket(ipv6),
        server(server),
        stopRequested(false),
        finished(false)
    {
    }

    ConnectionThread::~ConnectionThread()
    {
        stop();
        join();
    }

    bool ConnectionThread::accept(Network::TcpSocket& listener)
    {
        if (!listener.accept(socket))
            return false;

        label = Network::endpointToString(socket.getRemoteEndpoint());
        return true;
    }

    void ConnectionThread::start()
    {
        thread = std::thread(&ConnectionThread::run, this);
    }

    void ConnectionThread::stop()
    {
        stopRequested = true;
    }

    void ConnectionThread::join()
    {
        if (thread.joinable())
            thread.join();
    }

    bool ConnectionThread::isFinished() const
    {
        return finished;
    }

    const std::string& ConnectionThread::getLabel() const
    {
        return label;
    }

    bool ConnectionThread::send(ProtoHTTP::StatusCode status, ProtoHTTP::ContentType type,
                                FileTransfer::FileTransferSession* file, bool keepAlive)
    {
        std::lock_guard<std::mutex> lock(sendMutex);

        FileTransfer::FileTransferSession errorPage;
        if (!file && status != ProtoHTTP::OK)
        {
            ProtoHTTP::StatusCode ignored;
            if (server.htmlSerializer().open("error" + std::to_string(status) + ".html", errorPage, ignored))
            {
                file = &errorPage;
                type = ProtoHTTP::ContentType::HTML;
            }
        }

        uint64_t length = file ? file->getFileSize() : 0;
        std::string header = ProtoHTTP::HTTPbuilder::build(status, type, length, keepAlive);

        if (!socket.send(reinterpret_cast<const uint8_t*>(header.data()), header.size()))
            return false;

        while (file && !file->isFinished() && !stopRequested)
        {
            std::vector<uint8_t> chunk = file->readNextChunk(FILE_CHUNK_SIZE);
            if (file->hasFailed() || chunk.empty())
                return false;

            if (!socket.send(chunk.data(), chunk.size()))
                return false;
        }

        return !file || file->isFinished();
    }

    void ConnectionThread::run()
    {
        std::string buffer;
        uint8_t data[4096];
        bool keepOpen = true;

        while (keepOpen && !stopRequested)
        {
            if (!socket.waitForData(std::chrono::milliseconds(200)))
                continue;

            size_t received = 0;
            if (!socket.recv(data, sizeof(data), received))
                break;

            buffer.append(reinterpret_cast<char*>(data), received);

            server.log("[" + label + "]" + " Requisicao recebida!");
            size_t end;
            while (keepOpen && (end = buffer.find("\r\n\r\n")) != std::string::npos)
            {
                std::string request = buffer.substr(0, end + 4);
                buffer.erase(0, end + 4);
                keepOpen = handleRequest(request);
            }

            if (keepOpen && buffer.size() > ProtoHTTP::MAX_HEADER_SIZE)
            {
                server.log("[" + label + "]" + " Header maior que o limite");
                send(ProtoHTTP::REQUEST_HEADER_FIELDS_TOO_LARGE, ProtoHTTP::ContentType::UNKNOWN, nullptr, false);
                break;
            }
        }

        socket.close();
        server.log("Cliente desconectado: " + label);
        finished = true;
    }

    bool ConnectionThread::handleRequest(const std::string& request)
    {
        ProtoHTTP::ParsedRequest parsed;
        if (!ProtoHTTP::HTTPparser::parse(request, parsed))
        {
            send(ProtoHTTP::BAD_REQUEST, ProtoHTTP::ContentType::UNKNOWN, nullptr, false);
            server.log("[" + label + "]"+ " Bad request");
            return false;
        }
        server.log("[" + label + "]" + " Solicitou: " + parsed.path);

        FileTransfer::FileTransferSession file;
        ProtoHTTP::StatusCode status = ProtoHTTP::OK;

        const FileTransfer::FileSerializer& bucket = (parsed.type == ProtoHTTP::ContentType::HTML)
                                                         ? server.htmlSerializer()
                                                         : server.fileSerializer();
        if (!bucket.open(parsed.path, file, status))
        {
            server.log("[" + label + "]" + " Erro ao abrir arquivo: [" + std::to_string(status) + "]");
            return send(status, ProtoHTTP::ContentType::UNKNOWN, nullptr, parsed.keepAlive) && parsed.keepAlive;
        }

        return send(ProtoHTTP::OK, parsed.type, &file, parsed.keepAlive) && parsed.keepAlive;
    }
}
