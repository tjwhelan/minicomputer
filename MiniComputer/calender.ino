/*

  calendar.ino

*/

#define YEAR 2026 

#define SUN 0  // Days of week
#define MON 1
#define TUS 2
#define WED 3
#define THU 4
#define FRI 5
#define SAT 6

#define FIRST_OF_SEP TUS  /
#define FIRST_OF_OCT THU 
#define FIRST_OF_NOV SUN  
#define FIRST_OF_DEC TUS

uint8_t displayed_month = 9; // The current month being displayed
uint8_t current_month; // The month today is in. Do not get confused with displayed_month, see above
uint8_t current_day; // The current day

void draw_calendar(uint8_t first_of_month, uint8_t number_of_days){ // Draws the calendar (except for days of week)
  for (int i = 0; i < number_of_days; i++) {
    uint8_t x = ((i + first_of_month) % 7) * 18;  // Complex looking math for positions of the days
    uint8_t y = 16 + ((i + first_of_month) / 7) * 8;
    if (current_day == i + 1 && current_month == displayed_month) { // If day being displayed is today
      disp.setTextColor(BLACK, WHITE);
    } else {
      disp.setTextColor(WHITE, BLACK);
    }
    disp.setCursor(x, y);
    disp.print(i + 1);  // Because i is off by 1, we have to add 1 to i so it lines up with the days of the month
  }
}

void calendar_loop() {
  delay(300);  // Slight delay to prevent glitches.
  while (true) {
    left_current = digitalRead(LEFT);  // Read button states
    right_current = digitalRead(RIGHT);
    select_current = digitalRead(SELECT);
    exit_current = digitalRead(EXIT);

    if (left_previous == HIGH && left_current == LOW) {  // If left button pressed
      buttonPressBase();
      displayed_month --;
      if(displayed_month < 9){
        displayed_month = 9;
      }
    }
    if (right_previous == HIGH && right_current == LOW) {  // If right button pressed
      buttonPressBase();
      displayed_month ++;
      if(displayed_month > 12){
        displayed_month = 12;
      }
    }
    if (select_previous == HIGH && select_current == LOW) {  // If select button pressed
      clicks++;
    }
    if (exit_previous == HIGH && exit_current == LOW) {  // If exit button pressed
      clicks++;
      break;
    }

    DateTime now = rtc.now(); // Get data about the month and day from RTC
    current_day = now.day();
    current_month = now.month();

    disp.clearDisplay();  // Refresh display
    disp.setCursor(0, 0);
    switch(displayed_month){ // Convert month number to 3 letter abbreviation
      case 8:
        disp.print(F("Aug"));
        break;
      case 9:
        disp.print(F("Sep"));
        break;
      case 10:
        disp.print(F("Oct"));
        break;
      case 11:
        disp.print(F("Nov"));
        break;
      case 12:
        disp.print(F("Dec"));
        break;
    }
    disp.print(" ");
    disp.println(YEAR);
    disp.println(F("Su Mo Tu We Th Fr Sa"));  // The days of the week

    switch(displayed_month){ // Draw calender
      case 9:
        draw_calendar(FIRST_OF_SEP, 30);
        break;
      case 10:
        draw_calendar(FIRST_OF_OCT, 31);
        break;
      case 11:
        draw_calendar(FIRST_OF_NOV, 30);
        break;
      case 12:
        draw_calendar(FIRST_OF_DEC, 31);
        break;
    }

    disp.display();

    left_previous = left_current;  // Set previous button states
    right_previous = right_current;
    select_previous = select_current;
    exit_previous = exit_current;
  }
}