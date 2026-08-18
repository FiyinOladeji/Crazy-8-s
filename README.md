# Crazy 8s C++ Game Engine

A object-oriented C++ implementation of the classic card game **Crazy 8s**, supporting interactive human gameplay with automated AI opponents. Built with clean dynamic memory management, custom exception handling, and non-random pile flipping to ensure deterministic testing.

---

## Game Overview & Rules

The goal of the game is to be the first player to empty your hand.

* **Basic Turns:** On your turn, play a card matching either the active card's rank or suit[cite: 1, 7]. If you cannot or choose not to play, you must draw a card from the draw pile[cite: 2, 7]. Drawing ends your turn immediately[cite: 7].
* **Wild Eights:** Cards with rank **8** can be played on top of any rank or suit[cite: 1, 7]. Playing an 8 allows you to declare a new active suit for the next turn[cite: 2, 7].
* **Draw Pile Replenishment:** When the draw pile runs out, the discard pile (excluding the current top card) is flipped over to form a new draw pile[cite: 2, 7].
* **Game End:** The first player with 0 cards in hand wins[cite: 2, 6]. If the draw pile empties and cannot be replenished, the game ends in a draw[cite: 2, 6, 7].

---

## Code Architecture

| Class / Module | Description | Key Functions |
| :--- | :--- | :--- |
| `Card` | Represents an individual card with input validation and usage metrics[cite: 1, 4]. | `CanBePlayed()`, `Play()`, `rank()`, `suit()`[cite: 4] |
| `Player` | Manages player state (hand management, move validation, AI/human logic). | `PlayCard()`, `NextSuit()`, `AddToHand()`, `GetHandString()`[cite: 7] |
| `Game` | Controls overall game orchestration, deck loading, dealing, and turn cycles[cite: 2, 5]. | `LoadDeckFromFile()`, `Deal()`, `DrawCard()`, `RunGame()`, `MostPlayedSuit()`[cite: 5] |
| `main.cpp` | CLI entry point handling game configuration, prompts, and output. | `SetupPlayers()`, `SetupGame()`, `LoadDeck()` |

---

## Deck File Format

Decks are loaded from standard text files (`.txt`) containing one card per line[cite: 2, 5]. Each line must contain an alphanumeric **rank** and **suit** separated by whitespace[cite: 1, 2, 4]:

```text
8 Hearts
3 Diamonds
King Spades
10 Clubs
```

### 🛠️ Build & Execution Instructions

**Prerequisites**
* GCC, Clang, or any C++17 compatible compiler.
* Make (optional).

**Compilation**  
Compile all source files using standard C++ flags:

```bash
g++ -std=c++17 -Wall -Wextra main.cpp card.cpp game.cpp player.cpp -o crazy8s
```

## Example Setup FLow
1. Load Deck File: Enter path to deck file (e.g., deck.txt).

2. Player Configuration: Input total player count and specify whether each player is AI (y) or Human (n).

3. Starting Hand Size: Specify initial cards dealt per player.

### 🕹️ Gameplay Commands (Human Players)

* **Playing a Card:** Type `<rank> <suit>` matching a valid card in your hand (e.g., `8 Hearts` or `3 Diamonds`).
* **Drawing a Card:** Type `draw card` to draw a card from the draw pile.
* **Declaring a Suit (after playing an 8):** Type any valid suit name present in the active deck (e.g., `Spades`).
* **note:** Empty lines or non-alphanumeric card attributes will trigger input validation errors during load.