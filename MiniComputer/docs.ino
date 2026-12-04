/*

  docs.ino
  Up to 4 documents can be displayed here

*/

int8_t current_document; // Selected document
int8_t pageNum = 1;
bool readingDocument = false;

void docs_loop() {
  delay(300);  // Slight delay to prevent glitches.
  while (true) {
    left_current = digitalRead(LEFT);  // Read button states
    right_current = digitalRead(RIGHT);
    select_current = digitalRead(SELECT);
    exit_current = digitalRead(EXIT);

    //controls
    if (left_previous == HIGH && left_current == LOW) {  // If left button pressed
      if (!readingDocument) {
        buttonPressBase();
        current_document--;
        if (current_document < 0) {
          current_document = 3;
        }
      } else {
        if (pageNum != 1) {
          pageNum--;
        }
      }
    }
    if (right_previous == HIGH && right_current == LOW) {  // If right button pressed
      if (!readingDocument) {
        buttonPressBase();
        current_document++;
        if (current_document >= 4) {
          current_document = 0;
        }
      } else {
        switch (current_document) {
          case 0:
            if (pageNum < 14) {
              pageNum++;
            }
            break;
          case 1:
            if (pageNum < 2) {
              pageNum++;
            }
            break;
          case 2:
            if (pageNum < 1) {
              pageNum++;
            }
            break;
          case 3:
            if (pageNum < 1) {
              pageNum++;
            }
            break;
        }
      }
    }
    if (select_previous == HIGH && select_current == LOW) {  // If select button pressed
      if (!readingDocument) {
        buttonPressBase();
        readingDocument = true;
      }
    }
    if (exit_previous == HIGH && exit_current == LOW) {  // If exit button pressed
      clicks++;
      if (readingDocument) {
        readingDocument = false;
        pageNum = 1;
      } else {
        break;
      }
    }

    //displaying
    disp.clearDisplay();  // Refresh display
    if (!readingDocument) {
      disp.setCursor(0, 0);
      disp.print(F("Documents"));
      for (int i = 0; i < 4; i++) {
        disp.drawRect(0, i * 12 + 12, 128, 12, WHITE);
        disp.setCursor(2, i * 12 + 14);
        if (current_document == i) { // Adds a ">" to the start of the selected documents name
          disp.print(F(">"));
        }
        switch (i) {  // Document names
          case 0:
            disp.print(F("A note"));  
            break;
          case 1:
            disp.print(F("Nice spots"));
            break;
          case 2:
            disp.print(F("A misunderstanding"));
            break;
          case 3:
            break;
        }
      }
    } else {
      disp.setCursor(0, 0);
      switch (current_document) {  // Document contents
        case 0:
          switch (pageNum) {
            case 1:
              //<REDACTED>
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