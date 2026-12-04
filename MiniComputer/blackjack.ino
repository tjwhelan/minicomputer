/*
    blackjack.ino
*/

Card deck[52];
GameState state;

Hand playerHands[2];
uint8_t numHands = 1;
uint8_t activeHand = 0;
uint8_t deckPos = 0;

Hand dealerHand;
bool dealerHoleHidden = true;

int wins = 0, losses = 0, pushes = 0;
String message = "";
String resultLine1 = "", resultLine2 = "";

void buildDeck() {
  uint8_t i = 0;
  for (uint8_t s = 0; s < 4; s++)
    for (uint8_t r = 1; r <= 13; r++)
      deck[i++] = { r, s };
}

void shuffleDeck() {
  for (int i = 51; i > 0; i--) {
    int j = random(i + 1);
    Card tmp = deck[i];
    deck[i] = deck[j];
    deck[j] = tmp;
  }
  deckPos = 0;
}

Card drawCard() {
  if (deckPos >= 52) shuffleDeck(); // safety net, shouldn't normally trigger
  return deck[deckPos++];
}

int cardValue(Card c) {
  if (c.rank == 1) return 11;
  if (c.rank >= 10) return 10;
  return c.rank;
}

const char* rankStr(uint8_t rank) {
  switch (rank) {
    case 1:  return "A";
    case 10: return "10";
    case 11: return "J";
    case 12: return "Q";
    case 13: return "K";
    default: {
      static char buf[3];
      snprintf(buf, sizeof(buf), "%d", rank);
      return buf;
    }
  }
}

char suitChar(uint8_t suit) {
  switch (suit) {
    case 0: return (char)3; // Hearts
    case 1: return (char)4; // Diamonds
    case 2: return (char)5; // Clubs
    default: return (char)6; // Spades
  }
}

void resetHand(Hand &h) {
  h.count = 0;
  h.busted = false;
  h.stood = false;
  h.blackjack = false;
}

void addCard(Hand &h, Card c) {
  if (h.count < 8) h.cards[h.count++] = c;
}

int handValue(Hand &h) {
  int sum = 0, aces = 0;
  for (uint8_t i = 0; i < h.count; i++) {
    sum += cardValue(h.cards[i]);
    if (h.cards[i].rank == 1) aces++;
  }
  while (sum > 21 && aces > 0) { sum -= 10; aces--; }
  return sum;
}

bool canSplit() {
  return (numHands == 1) &&
         (playerHands[0].count == 2) &&
         (playerHands[0].cards[0].rank == playerHands[0].cards[1].rank);
}

void advanceHandOrDealer() {
  if (numHands == 2 && activeHand == 0 &&
      !playerHands[1].stood && !playerHands[1].busted) {
    activeHand = 1;
    return;
  }
  // all player hands resolved
  state = ST_DEALER;
  dealerHoleHidden = false;

  bool anyAlive = false;
  for (uint8_t i = 0; i < numHands; i++)
    if (!playerHands[i].busted) anyAlive = true;

  if (anyAlive) {
    while (handValue(dealerHand) < 17) {
      addCard(dealerHand, drawCard());
    }
  }
  if (handValue(dealerHand) > 21) dealerHand.busted = true;

  state = ST_RESULT;
}

void resolveHand(Hand &h, String &outMsg) {
  int p = handValue(h);
  int d = handValue(dealerHand);
  if (h.busted) { losses++; outMsg = "BUST - LOSE"; return; }
  if (h.blackjack && !(dealerHand.count == 2 && d == 21)) { wins++; outMsg = "BLACKJACK!"; return; }
  if (dealerHand.busted) { wins++; outMsg = "BUST - WIN"; return; }
  if (p > d) { wins++; outMsg = "WIN"; return; }
  if (p < d) { losses++; outMsg = "LOSE"; return; }
  pushes++; outMsg = "PUSH";
}

void buildResult() {
  if (numHands == 1) {
    resolveHand(playerHands[0], resultLine1);
    resultLine2 = "";
  } else {
    String m1, m2;
    resolveHand(playerHands[0], m1);
    resolveHand(playerHands[1], m2);
    resultLine1 = "H1:" + m1;
    resultLine2 = "H2:" + m2;
  }
  if (resultLine1.equals("WIN") || resultLine1.equals("BUST - WIN")) {
      tone(AUDIO, 50, 50);
    } else if (resultLine1.equals("LOSE") || resultLine1.equals("BUST - LOSE")) {
      tone(AUDIO, 300, 50);
  }
}

// ---------- Drawing ----------
void drawCardIcon(int x, int y, Card c, bool faceDown) {
  disp.drawRect(x, y, 16, 20, SSD1306_WHITE);
  if (faceDown) {
    disp.drawLine(x, y, x + 15, y + 19, SSD1306_WHITE);
    disp.drawLine(x + 15, y, x, y + 19, SSD1306_WHITE);
    return;
  }
  disp.setTextSize(1);
  disp.setTextColor(SSD1306_WHITE);
  disp.setCursor(x + 2, y + 2);
  disp.print(rankStr(c.rank));
  disp.setCursor(x + 2, y + 11);
  disp.cp437(true);
  disp.write(suitChar(c.suit));
}

void drawHandRow(Hand &h, int x0, int y0, bool hideFirst) {
  int x = x0;
  for (uint8_t i = 0; i < h.count; i++) {
    bool hide = hideFirst && (i == 1); // hide dealer's 2nd (hole) card
    drawCardIcon(x, y0, h.cards[i], hide);
    x += 18;
    if (x > 128 - 16) break; // avoid running off screen
  }
}

void render() {
  disp.clearDisplay();
  disp.setTextSize(1);
  disp.setTextColor(SSD1306_WHITE);

  // Dealer label / score
  disp.setCursor(0, 0);
  disp.print("DEALER");
  if (!dealerHoleHidden) {
    disp.setCursor(90, 0);
    disp.print(handValue(dealerHand));
  }
  drawHandRow(dealerHand, 0, 9, dealerHoleHidden);

  // Message line
  disp.setCursor(80, 54);
  if (state == ST_RESULT) {
    String line = resultLine2.length() ? (resultLine1 + " " + resultLine2) : resultLine1;
    disp.print(line);
  } else if (state == ST_PLAYER && canSplit()) {
    disp.print(message.length() ? message : "SPLIT AVAILABLE");
  } else {
    disp.print(message);
  }

  // Player label / score
  String label = (numHands == 2) ? (activeHand == 0 ? "HAND1" : "HAND2") : "YOU";
  disp.setCursor(0, 35);
  disp.print(label);
  disp.setCursor(90, 35);
  disp.print(handValue(playerHands[activeHand]));

  drawHandRow(playerHands[activeHand], 0, 44, false);

  disp.display();
}


void blackjack_game_setup() {
    randomSeed(analogRead(5) - millis());
    buildDeck();
    shuffleDeck();

    state = ST_DEAL;
    //reset
    numHands = 1;
    activeHand = 0;
    dealerHoleHidden = true;
    resetHand(playerHands[0]);
    resetHand(playerHands[1]);
    resetHand(dealerHand);
    //give player hand
    addCard(playerHands[0], drawCard());
    addCard(dealerHand, drawCard());
    addCard(playerHands[0], drawCard());
    addCard(dealerHand, drawCard());

    //natural blackjack
    if (handValue(playerHands[0]) == 21) {
        playerHands[0].blackjack = true;
        playerHands[0].stood = true;
    }
    message = "";
    resultLine1 = "";
    resultLine2 = "";
    state = ST_PLAYER;
    blackjack_game_loop();
}

void blackjack_game_loop() {
    delay(300);
    while(true) {
        left_current = digitalRead(LEFT);  // Read button states
        right_current = digitalRead(RIGHT);
        select_current = digitalRead(SELECT);
        exit_current = digitalRead(EXIT);

        switch (state) {
            case ST_PLAYER: {
                Hand &h = playerHands[activeHand];
                if (left_previous == HIGH && left_current == LOW) {  // If (HIT) left button pressed
                    buttonPressBase();
                    addCard(h, drawCard());
                    if (handValue(h) > 21) {
                    h.busted = true;
                    h.stood = true;
                    advanceHandOrDealer();
                    } else if (handValue(h) == 21) {
                    h.stood = true;
                    advanceHandOrDealer();
                    }
                }
                if (right_previous == HIGH && right_current == LOW) {  // If (STAY) right button pressed
                    buttonPressBase();
                    h.stood = true;
                    advanceHandOrDealer();
                }
                if (select_previous == HIGH && select_current == LOW && canSplit()) {  // If (SPLIT) select button pressed
                    buttonPressBase();
                    playerHands[1].cards[0] = playerHands[0].cards[1];
                    playerHands[1].count = 1;
                    playerHands[0].count = 1;
                    numHands = 2;
                    addCard(playerHands[0], drawCard());
                    addCard(playerHands[1], drawCard());
                    activeHand = 0;
                    message = "SPLIT!";
                }
                if (exit_previous == HIGH && exit_current == LOW) {  // If exit button pressed
                    clicks++; 
                    return;
                }
                break;
            }
            case ST_RESULT: {
                if (left_previous == HIGH && left_current == LOW) {  // If (HIT) left button pressed
                    blackjack_game_setup();
                }
                if (right_previous == HIGH && right_current == LOW) {  // If (STAY) right button pressed
                    blackjack_game_setup();
                }
                if (select_previous == HIGH && select_current == LOW && canSplit()) {  // If (SPLIT) select button pressed
                    blackjack_game_setup();
                }
                if (exit_previous == HIGH && exit_current == LOW) {  // If exit button pressed
                    clicks++; 
                    return;
                }
                break;
            }

            default:
                break;
        }
        if (state == ST_RESULT && resultLine1 == "") {
            buildResult();
        }
        render();

        left_previous = left_current;  // Set previous button states
        right_previous = right_current;
        select_previous = select_current;
        exit_previous = exit_current;
    }
}