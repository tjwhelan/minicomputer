/*

  home_screen.ino

*/

void home_screen_loop() {            // Main loop for the home screen
  left_current = digitalRead(LEFT);  // Read button states
  right_current = digitalRead(RIGHT);
  select_current = digitalRead(SELECT);
  exit_current = digitalRead(EXIT);

  if (left_previous == HIGH && left_current == LOW) {  // If left button pressed
    buttonPressBase();                                 // The base code of every button press event. See the main file for details
    current_app--;
    if (current_app < 0) {     // Make sure you don't select an app "-1", which doesn't exist
      current_app = APPS - 1;  // APPS - 1, because we start counting from 0
    }
  }
  if (right_previous == HIGH && right_current == LOW) {  // If right button pressed
    buttonPressBase();
    current_app++;
    if (current_app >= APPS) {
      current_app = 0;
    }
  }
  if (select_previous == HIGH && select_current == LOW) {  // If select button pressed
    buttonPressBase();
    switch (current_app) {  // Open the selected app
      case 0:  // Clock
        clock_loop();
        break;
      case 1:  // Calculator
        calc_loop();
        break;
      case 2:  // Docs
        docs_loop();
        break;
      case 3:  // Game
        game_main_menu();
        break;
      case 4:  // Music
        music_setup();
        break;
      case 5:  // Images
        images_loop();
        break;
      case 6:  // Settings
        settings_loop();
        break;
      case 7:  // Temperature and humidity
        //th_loop();
        break;
      case 8:  // Stats
        stats_loop();
        break;
      case 9:  // Calendar
        calendar_loop();
        break;
      case 10:                // Info
        disp.clearDisplay();  // Being a small app, I decided to program it here, instead of in it's own seperate file
        disp.setCursor(0, 0);
        disp.println(F("Mini Computer"));
        disp.println(F("Sep 21, 2023"));
        disp.drawBitmap(47, 31, icon, 32, 32, WHITE);
        disp.display();
        delay(2500);
        break;
      default:  // Others - If there is no code for an app, this is used instead
        //ni_loop();
        break;
    }
  }

  if (flashlight) {  // Flashlight
    digitalWrite(FLASHLIGHT, HIGH);
  } else {
    digitalWrite(FLASHLIGHT, LOW);
  }

  disp.clearDisplay();  // Refresh display
  disp.setCursor(0, 0);
  disp.drawBitmap(0, 0, home_screen, 128, 64, WHITE);                                 // Base image
  disp.drawRect((current_app % 8) * 16, 16 + (current_app / 8) * 16, 16, 16, WHITE);  // The rect around the seleected app is thicker, so this draws a larger rect to do that
  disp.print(app_names[current_app]);
  disp.display();

  left_previous = left_current;  // Set previous button states
  right_previous = right_current;
  select_previous = select_current;
  exit_previous = exit_current;
}