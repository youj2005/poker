#include "client.hpp"

int main(int argc, char* argv[]) {
    Client client;
    if (client.connectToServer("127.0.0.1", 8080) < 0) {
        return -1;
    }
    client.sendAction(CHECK);
    client.receiveGameState();
}