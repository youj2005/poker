#include <engine.hpp>

pair<uint32_t, HandRank> Engine::evaluate5(array<Card, 5> hand) {
    // Cactus Kev's algorithm for evaluating poker hands

    // Flush/Straight Flush eval
    uint32_t flushDraw = 0x0000F000;
    uint32_t flushVal = 0;
    uint32_t handVal = 0;
    HandRank handRank = HIGH_CARD;
    uint32_t otherVal = 1;
    for (const auto& card : hand) {
        flushDraw &= card.card_bits;
        flushVal |= card.card_bits;
        otherVal *= card.card_bits & 0xFF;
    }
    if (flushDraw) {
        handRank = FLUSH;
    }
    flushVal >= 16;
    handVal = flushes[flushVal];

    // Straight/High Card eval
    handVal = unique5[flushVal];
    if (handVal >= WHEEL_STRAIGHT_VAL) {
        if (flushDraw) {
            handRank = STRAIGHT_FLUSH;
            return {handVal, handRank};
        } else {
            handRank = STRAIGHT;
            return {handVal, handRank};
        }
    } else if (handVal > 0) {
        handRank = HIGH_CARD;
        return {handVal, handRank};
    } else if (flushDraw) {
        handRank = FLUSH;
        return {handVal, handRank};
    }
    
    // Rest
    uint16_t index = std::find(primeproducts, primeproducts + sizeof(primeproducts) / sizeof(primeproducts[0]), otherVal) - primeproducts;
    handVal = values[index];

    uint8_t twosfound = 0;
    uint8_t threesfound = 0;
    uint8_t foursfound = 0;
    unordered_map<uint8_t, uint8_t> numCount;
    for (const auto& card : hand) {
        numCount[card.number]++;
    }
    for (const auto& [num, count] : numCount) {
        if (count == 2) {
            twosfound++;
        } else if (count == 3) {
            threesfound++;
        } else if (count == 4) {
            foursfound++;
        }
    }
    if (foursfound > 0) {
        handRank = FOUR_OF_A_KIND;
    } else if (threesfound > 0 && twosfound > 0) {
        handRank = FULL_HOUSE;
    } else if (threesfound > 0) {
        handRank = THREE_OF_A_KIND;
    } else if (twosfound > 1) {
        handRank = TWO_PAIR;
    } else if (twosfound == 1) {
        handRank = ONE_PAIR;
    }
    return {handVal, handRank};
}

pair<uint32_t, HandRank> Engine::evaluate7(array<Card, 7> hand) {
    uint32_t handVal = 0xFFFFFFFF;
    HandRank handRank = HIGH_CARD;
    for (uint8_t i = 0; i < hand.size(); ++i) {
        for (uint8_t j = i + 1; j < hand.size(); ++j) {
            array<Card, 5> subHand = {hand[0], hand[1], hand[2], hand[3], hand[4]};
            uint8_t index = 0;
            for (size_t k = 0; k < hand.size(); ++k) {
                if (k != i && k != j) {
                    subHand[index++] = hand[k];
                }
            }

            auto result = evaluate5(subHand);
            if (result.first > handVal) {
                handRank = result.second;
                handVal = result.first;
            }
        }
    }
    return {handVal, handRank};
}

void Engine::timer(uint16_t ms)
{
    std::this_thread::sleep_for(std::chrono::milliseconds(ms));
    this -> finish = true;
}

void Engine::playHand() {
    this->deck.shuffle();

    for (auto& player : this->players) {
        player.clearHand();
        player.addCard(this->deck.dealCard());
    }
    for (auto& player : this->players) {
        player.addCard(this->deck.dealCard());
    }

    broadcastCallback(addToPot, this->players[this->gamestate.smallBlind], SMALL_BLIND);
    broadcastCallback(addToPot, this->players[this->gamestate.bigBlind], BIG_BLIND);
    while (this->gamestate.action_on != this->gamestate.last_raise) {
        Action action;
        uint32_t amount;
        CODE code = bettingRound(this->players[this->gamestate.action_on], action, amount);
        if (code != SUCCESS) {
            this->s_handler.broadcastError(this->players[this->gamestate.action_on].getSockfd(), code);
        }
        this->gamestate.action_on = (this->gamestate.action_on + 1) % this->players.size();
        broadcast();
    }
    this->deck.dealCard(); // Burn
    this->gamestate.board[0] = this->deck.dealCard();
    this->gamestate.board[1] = this->deck.dealCard();
    this->gamestate.board[2] = this->deck.dealCard();
    broadcast();
    for (int j = 0; j < 3; ++j) {
        this->gamestate.action_on = (this->gamestate.smallBlind + 1) % this->players.size();
        this->gamestate.last_raise = this->gamestate.action_on;
        while (this->gamestate.action_on != this->gamestate.last_raise) {
            if (this->players[this->gamestate.action_on].getActive()) {
                Action action;
                uint32_t amount;
                CODE code = bettingRound(this->players[this->gamestate.action_on], action, amount);
                if (code != SUCCESS) {
                    this->s_handler.broadcastError(this->players[this->gamestate.action_on].getSockfd(), code);
                }
            }
            this->gamestate.action_on = (this->gamestate.action_on + 1) % this->players.size();
        }
    }
}

CODE Engine::addPlayer(const string& name, int sockfd) {
    if (this->players.size() < MAX_PLAYERS) {
        for (const auto& player : this->players) {
            if (player.name == name) {
                return PLAYER_NOT_FOUND;
            }
        }
        Player newPlayer(name, sockfd);
        newPlayer.setBalance(1000);
        this->players.push_back(newPlayer);
        this->gamestate.playersInfo[this->gamestate.numPlayers++] = {name, sockfd};
        return SUCCESS;
    }
    return INVALID_PLAYER_COUNT;
}

CODE Engine::dropPlayer(const string& playerName) {
    auto it = std::find_if(this->players.begin(), this->players.end(), [&](const Player& p) { return p.name == playerName; });
    if (it != this->players.end()) {
        this->players.erase(it);
        this->gamestate.numPlayers--;
        return SUCCESS;
    }
    return PLAYER_NOT_FOUND;


CODE Engine::addToPot(Player& player, uint32_t amount) {
    if (amount > 0 && amount <= player.getBalance()) {
        player.setBalance(player.getBalance() - amount);
        this->gamestate.pot += amount;
        this->gamestate.currentBet = amount;
        return SUCCESS;
    } else if (amount > player.getBalance()) {
        return INSUFFICIENT_FUNDS;
    } else {
        return INVALID_BET_AMOUNT;
    }
}

template <class callable, class... arguments>
void Engine::broadcastCallback(callable&& f, arguments&&... args)
{
    std::invoke(std::forward<callable>(f), std::forward<arguments>(args)...);
    for (auto& player : this->players) {
        this->s_handler.broadcastGameState(player.getSockfd(), this->gamestate);
    }
}
void Engine::broadcast()
{
    for (auto& player : this->players) {
        this->s_handler.broadcastGameState(player.getSockfd(), this->gamestate);
    }
}

CODE Engine::validateAndApply(Player& player, Action& action, uint32_t& amount) {
    switch (action) {
        case CHECK:
            if (this->gamestate.currentBet > 0) {
                return INVALID_ACTION; // Cannot check when there is a bet
            }
            break;
        case CALL:
            return addToPot(player, this->gamestate.currentBet);
        case RAISE:
            if (amount <= this->gamestate.currentBet) {
                return INVALID_ACTION;
            }
            this->gamestate.currentBet = amount;
            return addToPot(player, amount);
        case FOLD:
            break;
        case ALL_IN:
            if (player.getBalance() < this->gamestate.currentBet) {
                return INSUFFICIENT_FUNDS;
            }
            addToPot(player, player.getBalance());
            break;
        default:
            return INVALID_ACTION;
    }
    return SUCCESS;
}

Engine::Engine() {
    while (true) {
        playHand();
        Player new_player = this->s_handler.acceptConnection();
        while ( new_player.getSockfd() != -1 ) {
            CODE code = addPlayer(new_player.name, new_player.getSockfd());
            if (code == SUCCESS) {
                this->s_handler.broadcastGameState(new_player.getSockfd(), this->gamestate);
            } else {
                this->s_handler.broadcastError(new_player.getSockfd(), code);
            }
            new_player = this->s_handler.acceptConnection();
        }
    }
}