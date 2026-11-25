#pragma once
#include <atomic>
#include <mutex>
#include <string>
#include <thread>
#include "network/tcpSocket.h"
#include "protocol/HTTPbuilder.h"
#include "protocol/HTTPparser.h"
#include "file/fileSerializer.h"

namespace Server
{
    class Server;

    class ConnectionThread
    {
    private:
        Network::TcpSocket socket;
        std::mutex sendMutex;
        Server& server;
        std::string label;

        std::thread thread;
        std::atomic<bool> stopRequested;
        std::atomic<bool> finished;

        void run();
        bool send(ProtoHTTP::StatusCode status, ProtoHTTP::ContentType type,
                  FileTransfer::FileTransferSession* file, bool keepAlive);
        bool handleRequest(const std::string& request);

    public:
        ConnectionThread(bool ipv6, Server& server);
        ~ConnectionThread();

        ConnectionThread(const ConnectionThread&) = delete;
        ConnectionThread& operator=(const ConnectionThread&) = delete;

        bool accept(Network::TcpSocket& listener);

        void start();
        void stop();
        void join();
        bool isFinished() const;
        const std::string& getLabel() const;
    };
}
