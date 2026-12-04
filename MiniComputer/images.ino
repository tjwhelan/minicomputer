/*

  images.ino
  Up to 4 images can be displayed here

*/

int8_t current_image; // The selected image

void images_loop() {
  delay(300);  // Slight delay to prevent glitches.
  while (true) {
    left_current = digitalRead(LEFT);  // Read buttons states
    right_current = digitalRead(RIGHT);
    select_current = digitalRead(SELECT);
    exit_current = digitalRead(EXIT);

    if (left_previous == HIGH && left_current == LOW) {  // If left button pressed
      buttonPressBase();
      current_image--;
      if (current_image < 0) {
        current_image = 3;
      }
    }
    if (right_previous == HIGH && right_current == LOW) {  // If right button pressed
      buttonPressBase();
      current_image++;
      if (current_image >= 4) {
        current_image = 0;
      }
    }
    if (select_previous == HIGH && select_current == LOW) {  // If select button pressed
      buttonPressBase();
      disp.clearDisplay();
      disp.setCursor(0, 0);
      switch (current_image) { // Images
        case 0:
          disp.drawBitmap(0, 0, arduino_image, 128, 64, WHITE); // Sample image
          break;
        case 1:
          //disp.drawBitmap(0, 0, [Your Image Here], 128, 64, WHITE); // Place custom images here
          break;
        case 2:
          //disp.drawBitmap(0, 0, [Your Image Here], 128, 64, WHITE);
          break;
        case 3:
          //disp.drawBitmap(0, 0, [Your Image Here], 128, 64, WHITE);
          break;
      }
      disp.display();
      delay(5000); // Images are displayed for 5 seconds
    }
    if (exit_previous == HIGH && exit_current == LOW) {  // If exit button pressed
      clicks++;
      break;
    }

    disp.clearDisplay();  // Refresh display
    disp.setCursor(0, 0);
    disp.print(F("Pictures"));
    for (int i = 0; i < 4; i++) {
      disp.drawRect(0, i * 12 + 12, 128, 12, WHITE);
      disp.setCursor(2, i * 12 + 14);
      if (current_image == i) { // Adds a ">" to the start of the selected images name
        disp.print(F(">"));
      }
      switch (i) { // Image names
        case 0:
          disp.print(F("Arduino"));
          break;
        case 1:
          disp.print(F(""));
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

    left_previous = left_current;  // Set previous states
    right_previous = right_current;
    select_previous = select_current;
    exit_previous = exit_current;
  }
}