#include <fstream>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>
#include "card.h"
#include "game.h"
#include "player.h"

 /**
 * @brief Loads cards from a file, populates game containers, and builds the valid suits collection.
 * 
 * Reads card definitions formatted as "<rank> <suit>" line-by-line using heap allocation (`new`).
 * Populates `deck` in file order (index 0 is first line) and `draw_pile` in reverse order (index 0 is last line).
 * Tracks unique suit names in the `suits` vector.
 * 
 * @param filename Path to the input deck definition file.
 * @throws std::runtime_error If the file cannot be opened, or if line formats are malformed / card arguments are invalid.
 */
void Game::LoadDeckFromFile(std::string const& filename) {
    std::ifstream file(filename);
    if (!file.is_open()) throw std::runtime_error("Could not open file.");
    std::string line, r, s;
    while (std::getline(file, line)) {
        std::stringstream ss(line);
        if (!(ss >> r >> s)) throw std::runtime_error("Invalid format.");
        std::string extra;
        if (ss >> extra) throw std::runtime_error("Invalid format.");
        try {
            Card* c = new Card(r, s);
            deck.push_back(c);
            bool exists = false;
            for (const std::string& suit_name : suits) {
                if (suit_name == s) exists = true;
            }
            if (!exists) suits.push_back(s);
        } catch (...) { throw std::runtime_error("Invalid card."); }
    }
    for (int i = deck.size() - 1; i >= 0; --i) draw_pile.push_back(deck.at(i));
}


/**
 * @brief Instantiates a new heap-allocated Player object and appends it to the game's players list.
 * 
 * @param is_AI Flag declaring if the new player is AI (true) or Human (false).
 */
void Game::AddPlayer(bool is_AI) {
    players.push_back(new Player(is_AI));
}



/**
 * @brief Draws the top card from the draw pile into the specified player's hand.
 * 
 * Takes the last card from `draw_pile`. If `draw_pile` is empty, it reshuffles by moving all but
 * the top card from `discard_pile` into `draw_pile` in un-shuffled reverse order, printing a reset notice.
 * 
 * @param p Pointer to the target Player receiving the drawn card.
 * @throws std::runtime_error If `draw_pile` is empty and `discard_pile` has fewer than 2 cards.
 */
void Game::DrawCard(Player* p) {
    if (draw_pile.empty()) {
        if (discard_pile.size() < 2) throw std::runtime_error("No cards.");
        std::cout << "Draw pile empty, flipping the discard pile." << std::endl;
        Card* top = discard_pile.back();
        discard_pile.pop_back();
        while (!discard_pile.empty()) {
            draw_pile.push_back(discard_pile.back());
            discard_pile.pop_back();
        }
        discard_pile.push_back(top);
    }
    p->AddToHand(draw_pile.back());
    draw_pile.pop_back();
}


/**
 * @brief Deals starting hands to all registered players and sets up the initial discard pile.
 * 
 * Pops the top card from `draw_pile` into `discard_pile` to begin play. Then deals `num_cards` to each
 * player one at a time in round-robin sequence starting at Player 0.
 * 
 * @param num_cards Number of cards to distribute to each player's hand.
 * @return Card* Pointer to the initial top card placed on the discard pile.
 */
Card* Game::Deal(std::size_t num_cards) {
    Card* first = draw_pile.back();
    draw_pile.pop_back();
    discard_pile.push_back(first);
    for (std::size_t i = 0; i < num_cards; ++i) {
        for (Player* p : players) DrawCard(p);
    }
    return first;
}



/**
 * @brief Calculates which suit in the game deck has been played the most times overall.
 * 
 * Sums the `times_played()` metric across every card matching each unique suit in `suits`.
 * In case of ties, returns any one of the tied suits.
 * 
 * @return std::string Name of the suit with the highest combined play count.
 */
std::string Game::MostPlayedSuit() {
    std::string best; std::size_t max_p = 0;
    for (const std::string& s : suits) {
        std::size_t count = 0;
        for (Card* c : deck) if (c->suit() == s) count += c->times_played();
        if (count >= max_p) { max_p = count; best = s; }
    }
    return best;
}




/**
 * @brief Executes the main Crazy 8s game loop until a player wins or a stalemate occurs.
 * 
 * Iterates round-robin turns through all players:
 * - Announces player turn.
 * - Prompts/invokes Player::PlayCard.
 * - Handles play actions: announces played card, invokes Player::NextSuit if rank is "8", updates active card metrics,
 *   and moves played card to `discard_pile`.
 * - Handles draw actions: draws card using Game::DrawCard. If the draw pile cannot be replenished, prints failure message and terminates.
 * - Detects win state immediately when any player's hand count reaches 0.
 * 
 * @return int The 0-based index of the winning Player, or -1 if the game ends in a draw/stalemate.
 */
int Game::RunGame() {
    std::string a_r = discard_pile.back()->rank();
    std::string a_s = discard_pile.back()->suit();

    while (true) {
        for (std::size_t i = 0; i < players.size(); ++i) {
            std::cout << "Player " << i << "'s turn!" << std::endl;

            Card* p = players.at(i)->PlayCard(a_r, a_s);

            if (p) {
                std::string played_rank = p->rank();
                std::string played_suit = p->suit();

                a_r = played_rank;
                a_s = played_suit;

                if (played_rank == "8") {
                    std::string new_suit = players.at(i)->NextSuit(suits, a_s);
                    a_s = new_suit;
                    std::cout << "Player " << i << " plays "
                              << played_rank << " " << played_suit
                              << " and changes the suit to " << a_s
                              << "." << std::endl;
                } else {
                    std::cout << "Player " << i << " plays "
                              << played_rank << " " << played_suit
                              << "." << std::endl;
                }

                discard_pile.push_back(p);

                if (players.at(i)->GetHandSize() == 0) return i;
            } else {
                try {
                    DrawCard(players.at(i));
                    std::cout << "Player " << i << " draws a card." << std::endl;
                } catch (...) {
                    std::cout << "Player " << i << " cannot draw a card." << std::endl;
                    return -1;
                }
            }
        }
    }
}