#include <sockethandler.hpp>
#include <arpa/inet.h>

SocketHandler::SocketHandler(int port) {
    this->server_fd = socket(AF_INET, SOCK_STREAM, 0);
    this->server_addr.sin_family = AF_INET;
    this->server_addr.sin_port = htons(port);
    this->server_addr.sin_addr.s_addr = INADDR_ANY;
    this->port = port;
    bind(this->server_fd, (struct sockaddr*)&this->server_addr, sizeof(this->server_addr));
    listen(this->server_fd, MAX_PLAYERS);
}

void SocketHandler::getAction(int sockfd, Action& action, uint32_t& amount) {
    char buffer[sizeof(Action) + sizeof(uint32_t)];
    int code = recv(sockfd, (void *)buffer, sizeof(buffer), 0);
    while (code < 0) {
        recv(sockfd, (void *)buffer, sizeof(buffer), 0);
    }
    Action action = *reinterpret_cast<Action*>(buffer);
    uint32_t amount = *reinterpret_cast<uint32_t*>(buffer + sizeof(Action));
}

void SocketHandler::broadcastGameState(int sockfd, GameState& gamestate) {
    send(sockfd, (void *)&gamestate, sizeof(GameState), 0);
}

void SocketHandler::broadcastError(int sockfd, CODE code) {
    send(sockfd, (void*)&code, sizeof(CODE), 0);
}

Player SocketHandler::acceptConnection() {
    sockaddr_in client_addr;
    socklen_t addrlen = sizeof(client_addr);
    int new_socket = accept(this->server_fd, (struct sockaddr *)&client_addr, &addrlen);
    char clientIP[INET_ADDRSTRLEN];
    inet_ntop(AF_INET, &(client_addr.sin_addr), clientIP, INET_ADDRSTRLEN);
    return Player(clientIP, new_socket);
}


CODE SocketHandler::pollAction(Player& player, Action& action, uint32_t& amount) {
    auto fut = std::async(std::launch::async, [&]{ this->getAction(player.getSockfd(), action, amount); });
    if (fut.wait_for(std::chrono::seconds(5)) == std::future_status::ready) {
        player.setAction(action);
    } else {
        return TIMEOUT;
    }
    while (validateAndApply(player, action, amount) != SUCCESS) {
        fut = std::async(std::launch::async, [&]{ return this->s_handler.getAction(player.getSockfd(), action, amount); });
        if (fut.wait_for(std::chrono::seconds(5)) == std::future_status::ready) {
            player.setAction(action);
        } else {
            return TIMEOUT;
        }
    }
}