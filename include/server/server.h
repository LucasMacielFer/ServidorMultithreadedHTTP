#pragma once
#include <atomic>
#include <list>
#include <mutex>
#include <string>
#include "file/fileSerializer.h"
#include "network/tcpSocket.h"
#include "server/connectionThread.h"

#define SERVER_BUCKET_PATH "server_bucket"
#define HTML_BUCKET_PATH "html"

namespace Server
{
    class Server
    {
    private:
        FileTransfer::FileSerializer fileBucket;
        FileTransfer::FileSerializer htmlBucket;
        std::atomic<bool> running;

        Network::TcpSocket listener4;
        Network::TcpSocket listener6;

        std::mutex connectionsMutex;
        std::list<ConnectionThread> connections;
        std::mutex outputMutex;

        void acceptLoop();
        void acceptFrom(Network::TcpSocket& listener, bool ipv6);
        void removeFinishedConnections();
        void shutdown();

    public:
        Server();

        void start();
        void stop();

        void log(const std::string& line);
        const FileTransfer::FileSerializer& fileSerializer() const;
        const FileTransfer::FileSerializer& htmlSerializer() const;
    };
}
