#ifndef HTTP_SERVER_H
#define HTTP_SERVER_H
#include <string>
#include <sys/types.h>
#include <sys/socket.h>
#include <unordered_map>
#include <utility>
#include <vector>
#include <engine.hpp>
#include <mutex>

using namespace std;

namespace server
{
    class Server
    {
        public:
            Server(int port);
            ~Server();

        private:
            int m_Port;
            int m_Socket;
            bool finish;
            struct sockaddr_in m_ServerAddress;
            socklen_t m_AddrLen;
            unordered_map<string, uint16_t> balances;
            mutex m_Player_Mutex;
            Engine* m_Engine;
            bool startServer();
            void handleClient(int sockfd, char* clientIP, int clientPort, int clientSocket, char* buffer);
            void timer();
    };
}

#endif