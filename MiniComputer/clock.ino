/*

  clock.ino
  Displays the time, also has a timer feature

*/

void clock_loop() {
  delay(300);                          // Wait 300 ms, to prevent instantly opening the timer
  while (true) {                       // Infinite loop, to simulate the loop() function
    left_current = digitalRead(LEFT);  // Read buttons
    right_current = digitalRead(RIGHT);
    select_current = digitalRead(SELECT);
    exit_current = digitalRead(EXIT);

    if (left_previous == HIGH && left_current == LOW) {  // If left button pressed
      clicks++;                                          // No beep, but it'll still count as a click
    }
    if (right_previous == HIGH && right_current == LOW) {  // If right button pressed
      clicks++;
    }
    if (select_previous == HIGH && select_current == LOW) {  // If select button pressed
      buttonPressBase();
      timer_loop();  // Open timer
    }
    if (exit_previous == HIGH && exit_current == LOW) {  // If exit button pressed
      clicks++;
      break;
    }

    disp.clearDisplay();  // Refresh display
    disp.setCursor(0, 0);
    disp.setTextSize(2);

    DateTime now = rtc.now();  // Display time. For now, there are no trailing 0's. So: 03:06 = 3:6
    if(now.hour() < 10){ // Leading 0
      disp.print("0");
    }
    disp.print(now.hour());
    disp.print(":");
    if(now.minute() < 10){ // Leading 0
      disp.print("0");
    }
    disp.print(now.minute());

    disp.setTextSize(1);
    disp.println(F("\n\n"));
    disp.println(F("Press SELECT to open timer"));
    disp.display();

    left_previous = left_current;  // Set previous button states
    right_previous = right_current;
    select_previous = select_current;
    exit_previous = exit_current;
  }
}