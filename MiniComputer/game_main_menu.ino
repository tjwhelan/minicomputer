/*

  game_main_menu.ino
  Main menu for the Game app

*/
int8_t current_game;

void game_main_menu() { // Main menu of the game
  delay(300); // Wait 300 ms, to prevent glitches
  while (true) {
    left_current = digitalRead(LEFT);  // Read button states
    right_current = digitalRead(RIGHT);
    select_current = digitalRead(SELECT);
    exit_current = digitalRead(EXIT);

    if (left_previous == HIGH && left_current == LOW) {  // If left button pressed
      buttonPressBase();
      current_game--;
      if(current_game < 0){
        current_game = 1;
      }
    }
    if (right_previous == HIGH && right_current == LOW) {  // If right button pressed
      buttonPressBase();
      current_game++;
      if(current_game >= 2){
        current_game = 0;
      }
    }
    if (select_previous == HIGH && select_current == LOW) {  // If select button pressed
      buttonPressBase();
      switch (current_game) {
        case 0: //breakout
          breakout_game_setup();
          break;
        case 1:
          blackjack_game_setup();
          break;
      }
    }
    if (exit_previous == HIGH && exit_current == LOW) {  // If exit button pressed
      clicks++; 
      break;
    }

    disp.clearDisplay();  // Refresh display
    disp.setCursor(0, 0);
    disp.print(F("Games"));
    for (int i = 0; i < 4; i++) {
      disp.drawRect(0, i * 12 + 12, 128, 12, WHITE);
      disp.setCursor(2, i * 12 + 14);
      if (current_game == i) { // Adds a ">" to the start of the selected images name
        disp.print(F(">"));
      }
      switch (i) { // Image names
        case 0:
          disp.print(F("Breakout"));
          break;
        case 1:
          disp.print(F("Blackjack")); // If you make custom images, make sure to give them names
          break;
        case 2:
          disp.print(F(""));
          break;
        case 3:
          disp.print(F(""));
          break;
      }
    }
    disp.display();

    left_previous = left_current;  // Set previous button states
    right_previous = right_current;
    select_previous = select_current;
    exit_previous = exit_current;
  }
}

