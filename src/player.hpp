#ifndef PLAYER_HPP
#define PLAYER_HPP

#include <util.hpp>
#include <string>
#include <observe.hpp>

using std::string;

class Player {
    private:
        vector<Card> hand;
        const int sockfd;
        uint32_t balance = 0;
        Action action = CHECK;
        
    public:
        string name;
        Player(string playerName, int sockfd);
        CODE addCard(const Card& card);
        void clearHand();
        const vector<Card>& getHand() const {
            return this->hand;
        }
        int getSockfd() const {
            return this->sockfd;
        }
        void setBalance(uint32_t amount) {
            this->balance = amount;
        }
        uint32_t getBalance() const {
            return this->balance;
        }
        void setName(const string& playerName) {
            this->name = playerName;
        }
        void setAction(Action action) {
            this->action = action;
        }
        Action getAction() const {
            return this->action;
        }
};

#endif