#ifndef ENGINE_HPP
#define ENGINE_HPP

#include <array>
#include <arrays/flush.hpp>
#include <arrays/unique5.hpp>
#include <arrays/primeproducts.hpp>
#include <arrays/values.hpp>
#include <deck.hpp>
#include <chrono>
#include <thread>
#include <iostream>
#include <fstream>
#include <player.hpp>
#include <atomic>
#include <sockethandler.hpp>
#include <future>

using std::array;
using std::pair;
using std::unordered_map;
using std::vector;
using std::string;
using std::atomic;


class Engine {
    public:
        Engine();
        ~Engine();
        GameState gamestate;
    
    private:
        Deck deck;
        vector<Player> players;
        atomic<bool> finish = false;
        pair<uint32_t, HandRank> evaluate5(array<Card, 5> hand);
        pair<uint32_t, HandRank> evaluate7(array<Card, 7> hand);
        SocketHandler s_handler = SocketHandler(8080);
        void timer(uint16_t ms);
        void playHand();
        CODE addPlayer(const string& playerName, int sockfd);
        CODE dropPlayer(const string& playerName);
        CODE pollAction(Player& player, Action& action, uint32_t& amount);
        CODE addToPot(Player& player, uint32_t amount);
        template <class callable, class... arguments>
        void broadcastCallback(callable&&f, arguments&&... args);
        void broadcast();
        CODE validateAndApply(Player& player, Action& action, uint32_t& amount);
};

#endif