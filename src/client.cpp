#include "client.hpp"
#include <arpa/inet.h>

int Client::connectToServer(const string& ip, uint16_t port) {

    this->sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (this->sockfd < 0) {
        return -1;
    }

    sockaddr_in serv_addr;
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(port);

    if (inet_pton(AF_INET, ip.c_str(), &serv_addr.sin_addr) <= 0) {
        return -1;
    }

    if (connect(this->sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        return -1;
    }

    if (receiveGameState() < 0) {
        return -1;
    }

    this->server_ip = ip;
    this->server_port = port;

    return sockfd;
}

int Client::sendAction(Action action, uint32_t amount) {
    char buffer[sizeof(Action) + sizeof(uint32_t)];
    *reinterpret_cast<Action*>(buffer) = action;
    *reinterpret_cast<uint32_t*>(buffer + sizeof(Action)) = amount;
    int code = send(this->sockfd, (void *)buffer, sizeof(buffer), 0);
    if (code < 0) {
        return -1;
    }
    return 0;
}

int Client::receiveGameState() {
    char buffer[sizeof(GameState)];
    int code = recv(this->sockfd, (void *)buffer, sizeof(buffer), 0);
    if (code < 0) {
        return -1;
    }
    this->gameState = *reinterpret_cast<GameState*>(buffer);
    return 0;
}