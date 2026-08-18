#include <iostream>
#include <sstream>
#include <string>
#include <vector>
#include "player.h"

using std::vector, std::string, std::size_t;


/**
 * @brief Construct a new Player object.
 * 
 * @param is_AI_ Boolean flag indicating whether the player is controlled by AI (true) or human (false).
 */
Player::Player(bool is_AI_) : is_AI{is_AI_}, hand{} {}




/**
 * @brief Adds a card pointer to the back of the player's hand.
 * 
 * Ensures the hand remains ordered from least recently added (front) to most recently added (back).
 * 
 * @param c Pointer to the Card instance to add.
 */
void Player::AddToHand(Card* c) {
    hand.push_back(c);
}



/**
 * @brief Retrieves the number of cards currently in the player's hand.
 * 
 * @return size_t The count of cards in the hand.
 */
size_t Player::GetHandSize() {
    return hand.size();
}


/**
 * @brief Formats the player's hand as a comma-separated string representation.
 * 
 * Listed from oldest card (front) to newest card (back). Cards are formatted as
 * "<rank> <suit>", separated by ", ".
 * 
 * @return std::string The formatted string of cards in hand.
 */
std::string Player::GetHandString() {
    std::stringstream ss; 
    for (size_t i = 0; i < hand.size(); ++i) {
        Card* card = hand.at(i);
        ss << card->rank() << " " << card->suit();
        if (i < hand.size() - 1) {
            ss << ", ";
        }
    }
    return ss.str();
}


/**
 * @brief Prompts or calculates the card to play based on the current active card.
 * 
 * Increments the chosen card's play count using Card::Play(). Returns nullptr if no card is played
 * (requiring a draw).
 * - AI: Plays the first legal card found in the hand from front to back, or returns nullptr if none exist.
 * - Human: Displays hand and active targets, prompts for user input, validates hand ownership and legal play status,
 *   and reprompts on invalid entries until a legal choice or "draw card" is entered.
 * 
 * @param active_rank The rank of the active top card on the discard pile.
 * @param active_suit The suit of the active top card on the discard pile.
 * @return Card* Pointer to the played card, or nullptr if drawing a card.
 */
Card* Player::PlayCard(std::string const& active_rank, std::string const& active_suit) {
    if (is_AI) {
        for (size_t i = 0; i < hand.size(); ++i) {
            if (hand.at(i)->CanBePlayed(active_rank, active_suit)) {
                Card* chosen = hand.at(i);
                hand.erase(hand.begin() + i);
                chosen->Play();
                return chosen;
            }
        }
        return nullptr;
    } else {
        std::cout << "Your hand contains: " << GetHandString() << "." << std::endl;
        std::cout << "The next card played must be a " << active_rank << " or " << active_suit << "." << std::endl;
        std::cout << "What would you like to play? (enter \"draw card\" to draw a card)" << std::endl;

        std::string line;
        std::getline(std::cin >> std::ws, line);

        while (true) {
            if (line == "draw card") return nullptr;

            std::stringstream ss(line);
            std::string r, s, extra;

            if (!(ss >> r >> s) || (ss >> extra)) {
                std::cout << "Invalid card. Try again." << std::endl;
            } else {
                bool found = false;
                for (size_t i = 0; i < hand.size(); ++i) {
                    if (hand[i]->rank() == r && hand[i]->suit() == s) {
                        found = true;
                        if (hand[i]->CanBePlayed(active_rank, active_suit)) {
                            Card* chosen = hand[i];
                            hand.erase(hand.begin() + i);
                            chosen->Play();
                            return chosen;
                        } else {
                            std::cout << "You can't play that card. Try again." << std::endl;
                        }
                        break;
                    }
                }
                if (!found) {
                    std::cout << "You don't have that card. Try again." << std::endl;
                }
            }
            std::getline(std::cin, line);
        }
    }
}


/**
 * @brief Determines the suit to declare after an 8 card is played.
 * 
 * - AI: Automatically chooses to keep the current suit of the played 8 card without validation.
 * - Human: Prompts user to select a new suit, validates input against available suits in the game deck,
 *   and reprompts until a valid suit is provided.
 * 
 * @param suits Vector of valid suit strings present in the active deck.
 * @param suit The suit of the 8 card that was played.
 * @return std::string The chosen suit name.
 */
std::string Player::NextSuit(std::vector<std::string> const& suits, std::string const& suit) {
    if (is_AI) {
        return suit;
    }

    std::cout << "What suit would you like to declare?" << std::endl;

    std::string chosen;
    
    while (std::cin >> chosen) {
        bool valid = false;
        for (const std::string& s : suits) {
            if (s == chosen) {
                valid = true;
                break;
            }
        }

        if (valid) {
            return chosen;
        }

        
        std::cout << "That's not a suit in this deck. Try again." << std::endl;
    }

    
    return suit;
}