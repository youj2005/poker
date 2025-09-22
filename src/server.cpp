#include <vector>
#include <thread>
#include <server.hpp>
#include <iostream>
#include <chrono>
#include <arpa/inet.h>
#include <unistd.h>
#include <cstring>
#include <openssl/sha.h>
#include <fstream>

using std::cout;
using std::vector;
using std::endl;

using namespace server;
#define MAXLINE 1024


Server::Server(int port) : m_Port(port), m_AddrLen(sizeof(m_ServerAddress))
{
    m_ServerAddress.sin_family = AF_INET;
    m_ServerAddress.sin_addr.s_addr = INADDR_ANY;
    m_ServerAddress.sin_port = htons(m_Port);
    finish = false;
    if (!startServer())
    {
        cout << "Failed to start server" << endl;
    }
}

bool Server::startServer()
{
    m_Socket = socket(AF_INET, SOCK_STREAM, 0);
    if (m_Socket < 0)
    {
        cout << "Failed to create socket" << endl;
        return false;
    }
    if (bind(m_Socket, (const struct sockaddr*) &m_ServerAddress, sizeof(m_ServerAddress)) < 0)
    {
        cout << "Failed to bind socket" << endl;
        close(m_Socket);
        return false;
    }

    vector<std::thread> threads;

    threads.emplace_back(std::thread(&Server::timer, this));

    while (true)
    {
        cout << "Listening on " << m_Port << endl;
        char buffer[MAXLINE] = {0};
        listen(m_Socket, 128);
        int clientSocket = accept(m_Socket, (struct sockaddr*)&m_ServerAddress, &m_AddrLen);
        struct sockaddr_in clientAddress;
        getpeername(clientSocket, (struct sockaddr*)&clientAddress, &m_AddrLen);
        char* clientIP = inet_ntoa(clientAddress.sin_addr);
        int clientPort = ntohs(clientAddress.sin_port);
        recv(clientSocket, buffer, MAXLINE, 0);
        cout << "Received: " << buffer << endl;

        threads.emplace_back(std::thread(&Server::handleClient, this, m_Socket, clientIP, clientPort, clientSocket, buffer));

        for (vector<std::thread>::iterator it = threads.begin(); it != threads.end(); ) {
            if (it->joinable()) {
                it->join();
                it = threads.erase(it);
            } else {
                ++it;
            }
        }
        if (finish)
        {
            break;
        }
    }
    close(m_Socket);
    return true;
}

void Server::timer()
{
    std::this_thread::sleep_for(std::chrono::seconds(2*60));
    finish = true;
}