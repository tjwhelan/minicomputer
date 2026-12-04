/*

  breakout.ino
  The Game app itself. A Breakout style game

*/

Rect blocks[25];  // Blocks

Rect ball;
bool ball_dir_x;  // Direction of ball in x axis: false=left, true=right
bool ball_dir_y;  // Direction of ball in y axis: false=up, true=down
bool lost;        // Have you lost the game?
Rect paddle;

uint16_t score;

void breakout_game_setup() {
  delay(300); // Wait 300 ms, to prevent glitches
  while (true) {
    left_current = digitalRead(LEFT);  // Read button states
    right_current = digitalRead(RIGHT);
    select_current = digitalRead(SELECT);
    exit_current = digitalRead(EXIT);

    if (left_previous == HIGH && left_current == LOW) {  // If left button pressed
      buttonPressBase();
      difficulty--;
      if(difficulty < 1){
        difficulty = 1;
      }
    }
    if (right_previous == HIGH && right_current == LOW) {  // If right button pressed
      buttonPressBase();
      difficulty++;
      if(difficulty > 5){
        difficulty = 5;
      }
    }
    if (select_previous == HIGH && select_current == LOW) {  // If select button pressed
      buttonPressBase();
      breakout_game_start(); // Unlike most apps, this game needs initial setup
      breakout_game_loop();
    }
    if (exit_previous == HIGH && exit_current == LOW) {  // If exit button pressed
      clicks++; 
      break;
    }

    disp.clearDisplay();  // Refresh display
    disp.setCursor(0, 0);
    disp.print(F("Difficulty: "));
    disp.print(difficulty);
    disp.fillRect(0, 16, 34, 12, WHITE); // Start button
    disp.setCursor(2, 18);
    disp.setTextColor(BLACK);
    disp.print(F("Start"));
    disp.setTextColor(WHITE);
    disp.display();

    left_previous = left_current;  // Set previous button states
    right_previous = right_current;
    select_previous = select_current;
    exit_previous = exit_current;
  }
}

void breakout_game_start() {
  randomSeed(analogRead(5) - millis());  // Set seed for random number
  uint8_t x = 103;                       // Setup blocks
  uint8_t y = 2;
  for (uint8_t i = 0; i < 25; i++) {
    blocks[i] = Rect(x, y, 3, 10);
    blocks[i].simulated = true;
    x += 5;
    if (x > 123) {
      x = 103;
      y += 12;
    }
  }
  ball = Rect(random(61, 65), random(30, 32), 2, 2);  // Setup ball, paddle & score
  paddle = Rect(1, 4, 2, 8);
  score = 0;
}

void breakout_game_loop() {
  delay(300);  // Wait 300 ms, to prevent glitches
  while (true) {
    if (millis() % 50 < 4) { // Attempts to keep the frame rate down to 20 fps
      left_current = digitalRead(LEFT);  // Read button states
      right_current = digitalRead(RIGHT);
      select_current = digitalRead(SELECT);
      exit_current = digitalRead(EXIT);

      //paddle.y = ball.y - 4; // For cheat mode

      if (left_current == LOW) {  // If left button pressed - as long as button stays pressed, event executes
        paddle.y -= 2;            // Move paddle down
        if (paddle.y < 0) {
          paddle.y = 0;
        }
      }
      if (right_current == LOW) {  // If right button pressed - as long as button stays pressed, event executes
        paddle.y += 2;             // Move paddle up
        if (paddle.y + paddle.h > 63) {
          paddle.y = 63 - paddle.h;
        }
      }
      if (select_previous == HIGH && select_current == LOW) {  // If select button pressed
        buttonPressBase();
      }
      if (exit_previous == HIGH && exit_current == LOW) {  // If exit button pressed
        clicks++;
        break;
      }

      for (int i = 0; i < difficulty; i++) {  // Update ball position
        ball.x += ball_dir_x ? 1 : -1;
        ball.y += ball_dir_y ? 1 : -1;

        if (ball.x < 0) {  // If the ball is not caught by the paddle, you lose
          disp.setCursor(5, 5);
          disp.clearDisplay();
          disp.print(F("YOU LOSE"));
          disp.display();
          tone(AUDIO, 100, 300);
          delay(2000);

          lost = true;
          break; // Break out (no pun intended) of the for loop, so at higher difficulties, the message doesn't show multiple times
        }

        if (ball.y <= 0 || ball.y >= 63) {  // If the ball hits the top or bottom wall
          ball_dir_y = !ball_dir_y;
          tone(AUDIO, 200, 50);
        }
        if (ball.x >= 127) {   // If the ball hits the right wall
          ball_dir_x = false;  // The ball should always bounce left
          tone(AUDIO, 200, 50);
        }

        if (ball.touching(paddle, 1)) {  // If ball touches paddle
          ball_dir_x = true;             // The ball should always bounce right
          ball.x++;                      // Sometimes the ball seems to get "stuck" on the paddle for a bit, so this should help fix it
          tone(AUDIO, 200, 50);
        }
        for (uint8_t j = 0; j < 25; j++) {  // Check if ball touches a block
          if (blocks[j].simulated && blocks[j].touching(ball)) {
            tone(AUDIO, 300 + (score * 4), 50);  // Pitch increases with score
            score++;
            blocks[j].simulated = false;
            ball_dir_x = !ball_dir_x;
          }
        }
      }

      if (lost) {  // If you lost the game
        lost = false;
        break;
      }

      disp.clearDisplay();  // Refresh display

      disp.drawRect(-1, 0, 129, 64, WHITE);  // Draw wall
      for (uint8_t i = 0; i < 25; i++) {     // Draw blocks
        if (blocks[i].simulated) {
          disp.fillRect(blocks[i].x, blocks[i].y, blocks[i].w, blocks[i].h, WHITE);
        }
      }
      disp.fillRect(ball.x, ball.y, ball.w, ball.h, WHITE);          // Draw ball
      disp.fillRect(paddle.x, paddle.y, paddle.w, paddle.h, WHITE);  // Draw paddle

      disp.setCursor(0, 53);  // Score
      disp.print("Score:");
      disp.print(score);

      disp.display();

      left_previous = left_current;  // Set previous button states
      right_previous = right_current;
      select_previous = select_current;
      exit_previous = exit_current;
    }
  }
}