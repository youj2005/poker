#include <player.hpp>

Player::Player(string playerName, int sockfd) : name(playerName), sockfd(sockfd) {
    hand.reserve(2);
}

CODE Player::addCard(const Card& card) {
    if (hand.size() < 2) {
        hand.push_back(card);
        return SUCCESS;
    } else {
        return INVALID_ACTION;
    }
}

void Player::clearHand() {
    hand.clear();
}