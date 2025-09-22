#ifndef DECK_HPP
#define DECK_HPP

#include <util.hpp>
#include <random>
#include <vector>

using std::vector;

class Deck { 
    vector<Card> cards;
    int topCardIndex;

    public:
        Deck() {
            cards.reserve(MAX_CARDS);
            for (int suit = static_cast<int>(HEARTS); suit <= static_cast<int>(SPADES); ++suit) {
                for (int number = static_cast<int>(TWO); number <= static_cast<int>(ACE); ++number) {
                    cards.push_back({static_cast<Num>(number), static_cast<Suit>(suit)});
                }
            }
            shuffle();
        }
        void shuffle() { std::shuffle(cards.begin(), cards.end(), std::mt19937{std::random_device{}()}); }

        Card dealCard() {
            Card c = cards.back();
            cards.pop_back();
            return c;
        }
};

#endif