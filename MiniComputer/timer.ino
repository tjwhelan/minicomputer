/*

  timer.ino

*/

uint32_t millis_start;  // The time when the timer was started
uint8_t time_mins = 5;       // The length of the timer (in mins)
bool timer_started;     // Is the timer started?

void timer_loop() {
  delay(300);  // Wait 300 ms, to prevent the timer starting immediately
  while (true) {
    left_current = digitalRead(LEFT);  // Read buttons
    right_current = digitalRead(RIGHT);
    select_current = digitalRead(SELECT);
    exit_current = digitalRead(EXIT);

    if (left_previous == HIGH && left_current == LOW) {  // If left button pressed
      buttonPressBase();
      time_mins--;
      if (time_mins< 1) {
        time_mins= 1;
      }
    }
    if (right_previous == HIGH && right_current == LOW) {  // If right button pressed
      buttonPressBase();
      time_mins++;
      if (time_mins> 240) {
        time_mins= 240;
      }
    }
    if (select_previous == HIGH && select_current == LOW) {  // If select button pressed
      buttonPressBase();
      if (!timer_started) {
        millis_start = millis();
        timer_started = true;
      }
    }
    if (exit_previous == HIGH && exit_current == LOW) {  // If exit button pressed
      clicks++;                                          // No beep, but it'll still count as a click
      break;
    }

    uint8_t mins = time_mins- floor((millis() - millis_start) / 60000.0);  // Take care of timer stuff
    if (timer_started && mins == 0) {                                  // Time up!
      if (audio) {
        tone(AUDIO, 1000, 1000);
      }
      timer_started = false;  // Make sure it doesn't think the timer is still going
      delay(500);
    }

    disp.clearDisplay();  // Refresh display
    disp.setCursor(0, 0);
    if (timer_started) {
      disp.println(F("Timer started!"));
      disp.print(mins);
      if (mins == 1) {  // If 1 min is left: display "1 min left" instead of "1 mins left"
        disp.println(F(" min left"));
      } else {
        disp.println(F(" mins left"));
      }
    } else {
      disp.println(F("Set timer:"));
      disp.print(time_mins);
      disp.println(F(" mins"));
    }
    disp.setTextSize(1);
    disp.display();

    left_previous = left_current;  // Set previous button states
    right_previous = right_current;
    select_previous = select_current;
    exit_previous = exit_current;
  }
}