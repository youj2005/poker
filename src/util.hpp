#ifndef UTIL_HPP
#define UTIL_HPP

#include <cstdint>

#define WHEEL_STRAIGHT_VAL 1609
#define MAX_CARDS 52
#define MAX_PLAYERS 10
#define SMALL_BLIND 5
#define BIG_BLIND 10

enum Num {
    TWO = 2, THREE, FOUR, FIVE, SIX, SEVEN, EIGHT, NINE, TEN, JACK, QUEEN, KING, ACE
};

enum Suit {
    HEARTS = 0, DIAMONDS, CLUBS, SPADES
};

enum Action {
    CHECK = 0, CALL, RAISE, FOLD, ALL_IN
};

enum HandRank {
    HIGH_CARD = 0,
    ONE_PAIR,
    TWO_PAIR,
    THREE_OF_A_KIND,
    STRAIGHT,
    FLUSH,
    FULL_HOUSE,
    FOUR_OF_A_KIND,
    STRAIGHT_FLUSH,
    ROYAL_FLUSH
};

enum CODE {
    SUCCESS = 0,
    INVALID_ACTION = -1,
    INSUFFICIENT_FUNDS = -2,
    PLAYER_NOT_FOUND = -3,
    GAME_NOT_STARTED = -4,
    GAME_ALREADY_STARTED = -5,
    INVALID_PLAYER_COUNT = -6,
    INVALID_BET_AMOUNT = -7,
    TIMEOUT = -8,
};

struct GameState {
    uint32_t pot;
    uint32_t currentBet;
    array<pair<string, uint16_t>, MAX_PLAYERS> playersInfo;
    bool gameStarted;
    size_t smallBlind = 0;
    size_t bigBlind = 1;
    size_t action_on = 2;
    size_t last_raise = 1;
    array<Card, 5> board;
    int numPlayers = 0;
};

constexpr int num_primes[] = {2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37, 41, 43};

class Card {
    public:
        uint32_t card_bits = 0;
        Num number;
        Suit suit;

        Card(Num number, Suit suit) : number(number), suit(suit) {
            card_bits = card_bits | (1  << (14 + static_cast<int>(number))) | (1 << (12 + static_cast<int>(suit))) | (num_primes[static_cast<int>(suit)]);
        }
};

#endif