/*

  stats.ino
  millis() and amount of clicks are displayed here

*/

void stats_loop() {
  delay(300);  // Slight delay to prevent glitches.
  while (true) {
    left_current = digitalRead(LEFT);  // Read button states
    right_current = digitalRead(RIGHT);
    select_current = digitalRead(SELECT);
    exit_current = digitalRead(EXIT);

    if (left_previous == HIGH && left_current == LOW) {  // If left button pressed
      clicks++;
    }
    if (right_previous == HIGH && right_current == LOW) {  // If right button pressed
      clicks++;
    }
    if (select_previous == HIGH && select_current == LOW) {  // If select button pressed
      clicks++;
    }
    if (exit_previous == HIGH && exit_current == LOW) {  // If exit button pressed
      clicks++;
      break;
    }

    disp.clearDisplay();
    disp.setCursor(0, 0);
    disp.print(F("millis():"));
    disp.println(millis());
    disp.print(F("Clicks:"));
    disp.println(clicks);
    disp.display();

    left_previous = left_current;  // Set previous states
    right_previous = right_current;
    select_previous = select_current;
    exit_previous = exit_current;
  }
}