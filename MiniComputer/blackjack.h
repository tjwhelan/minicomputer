/*
    structs for blackjack
*/

struct Card {
  uint8_t rank; // 1=Ace, 2-10, 11=J, 12=Q, 13=K
  uint8_t suit; // 0=Hearts 1=Diamonds 2=Clubs 3=Spades
};

struct Hand {
  Card cards[8];
  uint8_t count;
  bool busted;
  bool stood;
  bool blackjack;
};

enum GameState {
    ST_DEAL,
    ST_PLAYER,
    ST_DEALER,
    ST_RESULT
};