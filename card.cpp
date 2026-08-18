#include <stdexcept>
#include <string>
#include "card.h"

/**
 * @brief Constructs a new Card object with a rank and suit.
 * * Validates that rank and suit strings are non-empty and strictly contain
 * alphanumeric characters (A-Z, a-z, 0-9). Initializes the played counter to 0.
 * * @param r The rank of the card (e.g., "8", "King").
 * @param s The suit of the card (e.g., "Hearts", "Spades").
 * @throws std::invalid_argument If r or s is empty, or contains non-alphanumeric characters.
 */
Card::Card(std::string r, std::string s) : rank_{r}, suit_{s}, times_played_{0} {
    if (r.empty() || s.empty()){
        throw std::invalid_argument("rank and suit cannot empty.");
    }

    for (char c : r) {
       
        bool isDigit = (c >= '0' && c <= '9');
        bool isUpper = (c >= 'A' && c <= 'Z');
        bool isLower = (c >= 'a' && c <= 'z');

        
        if (!(isDigit || isUpper || isLower)) {
            throw std::invalid_argument("rank is not alphanumeric.");
        }
    }

     for (char c : s) {
       
        bool isDigit = (c >= '0' && c <= '9');
        bool isUpper = (c >= 'A' && c <= 'Z');
        bool isLower = (c >= 'a' && c <= 'z');

        
        if (!(isDigit || isUpper || isLower)) {
            throw std::invalid_argument("suit is not alphanumeric.");
        }
    }
    
}


/**
 * @brief Retrieves the rank of the card.
 * * @return std::string The card's rank.
 */
std::string Card::rank() const {
  
    return rank_;
}


/**
 * @brief Retrieves the suit of the card.
 * * @return std::string The card's suit.
 */
std::string Card::suit() const {
    
    return suit_;
}


/**
 * @brief Retrieves the total number of times this card has been played.
 * * @return std::size_t Count of card plays.
 */
std::size_t Card::times_played() const {

    return times_played_;
}


/**
 * @brief Checks if this card can legally be played on top of an active card.
 * * A play is valid if this card's rank matches the active rank, this card's suit
 * matches the active suit, or this card is a wild 8 (rank_ == "8").
 * * @param r The rank of the currently active card on the discard pile.
 * @param s The suit of the currently active card on the discard pile.
 * @return true If the card is playable under Crazy 8 rules.
 * @return false If the card cannot be played.
 */
bool Card::CanBePlayed(std::string const& r, std::string const& s) const {
    

    return (r== rank_ || s == suit_ || rank_ == "8");

    return {};
}


/**
 * @brief Insertion operator to output a Card object to an output stream.
 * * Formats the card as "<rank> <suit>".
 * * @param os The target output stream.
 * @param card The Card object to print.
 * @return std::ostream& Reference to the output stream for chaining.
 */
std::ostream& operator<<(std::ostream& os, const Card& card) {
    return os << card.rank() << " " << card.suit();
}
