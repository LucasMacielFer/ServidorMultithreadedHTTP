#include "server/connectionThread.h"
#include "network/endpointUtils.h"
#include "server/server.h"
#include "protocol/framing.h"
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
        parser = protoHTTP::Parser::getInstance();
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

    bool ConnectionThread::send(/*TODO*/)
    {
        std::lock_guard<std::mutex> lock(sendMutex);
        //TODO: Montar a mensagem
    }

    void ConnectionThread::run()
    {
        //TODO: Faz sentido manter o loop assim?
        //Implementar
        while (!stopRequested)
        {
            if (!socket.waitForData(std::chrono::milliseconds(200)))
                continue;
        }
    }

    bool ConnectionThread::handleRequest()
    {
        //TODO fazer o parsing
    }
}
