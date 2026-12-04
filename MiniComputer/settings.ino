/*

  settings.ino
  Flashlight, audio, beep, and speaker volume can be turned on or off here

*/

int8_t current_setting;

void settings_loop() {
  delay(300);  // Slight delay to prevent glitches.
  while (true) {
    left_current = digitalRead(LEFT);  // Read button states
    right_current = digitalRead(RIGHT);
    select_current = digitalRead(SELECT);
    exit_current = digitalRead(EXIT);

    if (left_previous == HIGH && left_current == LOW) {  // If left button pressed
      buttonPressBase();
      current_setting--;
      if (current_setting < 0) {
        current_setting = 3;
      }
    }
    if (right_previous == HIGH && right_current == LOW) {  // If right button pressed
      buttonPressBase();
      current_setting++;
      if (current_setting >= 4) {
        current_setting = 0;
      }
    }
    if (select_previous == HIGH && select_current == LOW) {  // If select button pressed
      buttonPressBase();
      switch (current_setting) {
        case 0:
          flashlight = !flashlight;
          break;
        case 1:
          audio = !audio;
          break;
        case 2:
          beep = !beep;
          break;
        case 3:
          if (volume == 20) {
            volume = 0;
          } else {
            volume += 5;
          }
          dfplayer.volume(volume);
          break;
      }
    }
    if (exit_previous == HIGH && exit_current == LOW) {  // If exit button pressed
      clicks++;
      break;
    }

    if (flashlight) {  // Flashlight
      digitalWrite(FLASHLIGHT, HIGH);
    } else {
      digitalWrite(FLASHLIGHT, LOW);
    }

    disp.clearDisplay();  // Refresh display
    disp.setCursor(0, 0);
    disp.print(F("Settings"));
    for (int i = 0; i < 4; i++) {
      disp.setCursor(2, i * 12 + 14);
      disp.drawRect(0, i * 12 + 12, 128, 12, WHITE);
      if (current_setting == i) { // Adds a ">" to the start of the selected settings name
        disp.print(F(">"));
      }
      switch (i) { // Setting names and states
        case 0:
          disp.print(F("Flashlight - "));
          disp.print(flashlight ? "on" : "off");
          break;
        case 1:
          disp.print(F("Audio - "));
          disp.print(audio ? "on" : "off");
          break;
        case 2:
          disp.print(F("Beep - "));
          disp.print(beep ? "on" : "off");
          break;
        case 3:
          disp.print(F("Volume - "));
          disp.print(volume);
          break;
        
      }
    }
    disp.display();

    left_previous = left_current;  // Set previous states
    right_previous = right_current;
    select_previous = select_current;
    exit_previous = exit_current;
  }
}