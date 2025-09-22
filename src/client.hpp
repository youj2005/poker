#ifndef CLIENT_HPP
#define CLIENT_HPP

#include <util.hpp>

class Client {
    private:
        int sockfd;
        string server_ip = "";
        uint16_t server_port = -1;
        GameState gameState;

    public:
        int connectToServer(const string& ip, uint16_t port);
        int sendAction(Action action, uint32_t amount = 0);
        int receiveGameState();
        const GameState getGameState() const { return this->gameState; }
        int getSockfd() const {
            return this->sockfd;
        }
};

#endif