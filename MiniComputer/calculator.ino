/*

  calculator.ino
  A simple calculator

*/

const uint8_t PROGMEM calc_sprite[] = {  // 12x8 calculator sprite
  0b11111111,
  0b11100001,
  0b11111111,
  0b10000001,
  0b10000001,
  0b11111111,
  0b10101011,
  0b11010101,
  0b10101011,
  0b11010101,
  0b10101011,
  0b11111111
};

String opA = "";  // Operand A & B
String opB = "";
float opA_final = 0;  // opA & opB, converted to floats
float opB_final = 0;
float result = 0;  // The final answer

int8_t currentChracter;  // Current character
int8_t oper;             // Operator

uint8_t cursorTimer;  // Timer used to blink the cursor (|)

bool current_operand;  // Are we editing opA (false) or opB (true)?
bool answered;         // Has the answer generated?

char* charList = "0123456789.+-x/^";  // 0-9, +,-,x,/
char* charList2 = "0123456789.=";     // 0-9, =
char* charList3 = "lr";               // r=sqrt, l=log : operators

// Draws the UI
// length: the amount of buttons to print
// charList: the list of characters displayed in the buttons
void drawUI(uint8_t length, char* charList) {
  for (uint8_t x = 0; x < length; x++) {  // Draw buttons
    if (currentChracter == x) {           // If this is the selected button, highlight it
      disp.fillRect(0 + (x * 8), 13, 9, 11, WHITE);
      disp.setTextColor(BLACK);
    } else {
      disp.drawRect(0 + (x * 8), 13, 9, 11, WHITE);
      disp.setTextColor(WHITE);
    }
    disp.setCursor(2 + (x * 8), 15);
    disp.print(charList[x]);  // Print the character corresponding to the button
  }
}

// A special variant of drawUI - for charList3
void drawUI3() {
  for (uint8_t x = 0; x < 2; x++) {  // Draw buttons
    if (currentChracter - 16 == x) {
      disp.fillRect(0 + (x * 24), 24, 25, 11, WHITE);
      disp.setTextColor(BLACK);
    } else {
      disp.drawRect(0 + (x * 24), 24, 25, 11, WHITE);
      disp.setTextColor(WHITE);
    }
    disp.setCursor(3 + (x * 24), 25);
    switch (charList3[x]) {  // These operators have displayed text longer than 1 character
      case 'l':
        disp.print(F("log"));
        break;
      case 'r':
        disp.print(F("srt"));
        break;
    }
  }
}

// Draw the "?" button
void drawUIHelp() {
  if (currentChracter == -1) {  // The "?" button is -1 in the code
    disp.fillRect(118, 52, 9, 11, WHITE);
    disp.setTextColor(BLACK);
  } else {
    disp.drawRect(118, 52, 9, 11, WHITE);
    disp.setTextColor(WHITE);
  }
  disp.setCursor(120, 54);
  disp.print(F("?"));
}

void drawCursor() {  // Draw cursor (|)
  if (cursorTimer <= 6) {
    disp.print(F("|"));
  }
}

void calc_loop() {
  delay(300);                          // Slight delay to prevent glitches.
  while (true) {                       // Infinite loop to simulate the loop() function
    left_current = digitalRead(LEFT);  // Read button states
    right_current = digitalRead(RIGHT);
    select_current = digitalRead(SELECT);
    exit_current = digitalRead(EXIT);

    if (right_previous == HIGH && right_current == LOW) {  // If right button pressed
      buttonPressBase();
      currentChracter++;
      if (current_operand == false) {  // If opA is being edited, there are 18 buttons
        if (currentChracter >= 18) {
          currentChracter = -1;
        }
      } else if (current_operand == true) {  // If opB is being edited, there are only 12 buttons
        if (currentChracter >= 12) {
          currentChracter = -1;
        }
      }
    }

    if (left_previous == HIGH && left_current == LOW) {  // If left button pressed
      buttonPressBase();
      currentChracter--;               // Pretty simular to the code above
      if (current_operand == false) {  // opA
        if (currentChracter < -1) {
          currentChracter = 17;
        }
      } else if (current_operand == true) {  // opB
        if (currentChracter < -1) {
          currentChracter = 11;
        }
      }
    }

    if (select_previous == HIGH && select_current == LOW) {  // Enter button
      buttonPressBase();

      if (currentChracter == -1) {  // Help button, displays info about the calculator
        disp.clearDisplay();        // Info
        disp.setTextColor(WHITE);
        disp.setCursor(0, 0);
        disp.println(F("Very simple\ncalculator\n09-18-2023"));
        disp.drawBitmap(2, 50, calc_sprite, 8, 12, WHITE);
        disp.display();
        delay(2700);

        disp.clearDisplay();  // What the operators are
        disp.setCursor(0, 0);
        disp.println(F("Operators:\nlog=log10, srt=sqrt"));
        disp.drawBitmap(2, 50, calc_sprite, 8, 12, WHITE);
        disp.display();
        delay(2700);
      }

      if (currentChracter < 11 && currentChracter > -1) {  // If you pressed 0-9 or .
        if (current_operand == false) {                    // opA
          opA += charList[currentChracter];
        } else if (current_operand == true) {  // opB
          opB += charList[currentChracter];
        }
      }

      else if (current_operand == 0 && currentChracter < 16 && currentChracter > -1) {  // +,-,x,/,^ - operators
        oper = currentChracter;                                                         // Sets the operator to the one currently selected
        currentChracter = 0;
        current_operand = true;  // move on the opB
      }

      ///// CALCULATE!!! /////
      else if (current_operand == false && currentChracter >= 16) {  // log,sqrt - unary operators
        opA_final = opA.toDouble();                                  // Since these are unary operators, you don't need opB
        oper = currentChracter;                                      // Sets the operator to the one currently selected

        if (oper == 16) {  // log10
          result = log10(opA_final);
        } else if (oper == 17) {  // sqrt
          result = sqrt(opA_final);
        }

        answered = true;
      }

      else if (current_operand == true && currentChracter == 11) {  // = - for binary operators
        opA_final = opA.toDouble();                                 // Convert the operands from strings to numbers
        opB_final = opB.toDouble();

        if (oper == 11) {  // +
          result = opA_final + opB_final;
        } else if (oper == 12) {  // -
          result = opA_final - opB_final;
        } else if (oper == 13) {  // x
          result = opA_final * opB_final;
        } else if (oper == 14) {  // /
          result = (double)opA_final / (double)opB_final;
        } else if (oper == 15) {  // ^
          result = pow(opA_final, opB_final);
        }

        answered = true;
      }
    }

    if (exit_previous == HIGH && exit_current == LOW) {  // If exit button pressed
      clicks++;
      break;
    }

    cursorTimer++;  // Cursor timer stuff
    if (cursorTimer > 12) {
      cursorTimer = 0;
    }

    disp.clearDisplay();  // Refresh display

    disp.setCursor(2, 2);
    disp.setTextColor(WHITE);
    disp.drawRect(0, 0, 128, 11, WHITE);                // Text box
    disp.drawBitmap(2, 50, calc_sprite, 8, 12, WHITE);  // Calculator sprite

    if (answered == true) {                  // If answer generated
      if ((oper == 14 && opB_final == 0)) {  // Divide by 0
        disp.print(F("ERROR"));
      } else {                                   // Print the answer
        if (result - floor(result) < 0.00001) {  // If the result doesn't have a decimal, don't display it (eg. instead of 313.00000, display 313)
          disp.print((double)result, 0);
        } else {  // Else, display a decimal
          disp.print((double)result, 5);
        }
      }
      drawUI(12, charList2);
      drawUIHelp();
      disp.display();
      delay(6000); // Display answer for 6 seconds

      answered = false;
      opA_final = 0;
      opB_final = 0;
      opA = "";
      opB = "";
      currentChracter = 0;
      current_operand = false;
    }

    else {                             // During typing
      if (current_operand == false) {  // opA
        disp.print(opA);
        drawCursor();
        drawUI(16, charList);
        drawUI3();
        drawUIHelp();
      } else if (current_operand == true) {  // opB
        disp.print(opA);
        if (oper == 11) { // Print operator
          disp.print(F("+"));
        } else if (oper == 12) {
          disp.print(F("-"));
        } else if (oper == 13) {
          disp.print(F("x"));
        } else if (oper == 14) {
          disp.print(F("/"));
        } else if (oper == 15) {
          disp.print(F("^"));
        }
        disp.print(opB);
        drawCursor();
        drawUI(12, charList2);
        drawUIHelp();
      }
      disp.display();
    }

    left_previous = left_current;  // Set previous button states
    right_previous = right_current;
    select_previous = select_current;
    exit_previous = exit_current;

    delay(20);
  }
}