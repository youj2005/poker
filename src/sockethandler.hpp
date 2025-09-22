#ifndef SOCKETHANDLER_HPP
#define SOCKETHANDLER_HPP

#include <observe.hpp>
#include <util.hpp>
#include <netinet/in.h>
#include <player.hpp>

class SocketHandler {
    private:
        int server_fd;
        sockaddr_in server_addr;
        int port;
        void getAction(int sockfd, Action& action, uint32_t& amount);

    public:
        SocketHandler(int port);
        void broadcastGameState(int sockfd, GameState& gamestate);
        void broadcastError(int sockfd, CODE code);
        Player acceptConnection();
};

#endif