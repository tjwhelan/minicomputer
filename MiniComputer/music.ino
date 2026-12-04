/*

  music.ino
  Plays 1 bit songs at 6 different speeds

*/

int8_t current_song;
int8_t playlist_len = 14;
bool isPlaying = false;
bool songChanged;

int16_t cursorx1, cursory1;
uint16_t w, h;
char* songName;
char* artistName;

void music_setup() {
  Serial.println(F("MP3 player setup"));
  songChanged = true;
  current_song = 1;
  Serial.println(volume);
  music_loop();
}

void music_loop() {
  delay(300);  // Slight delay to prevent glitches.
  while (true) {
    left_current = digitalRead(LEFT);  // Read button states
    right_current = digitalRead(RIGHT);
    select_current = digitalRead(SELECT);
    exit_current = digitalRead(EXIT);

    if (left_previous == HIGH && left_current == LOW) {  // If left button pressed
      buttonPressBase();
      current_song--;
      songChanged = true;
      if (current_song < 1) {
        current_song = playlist_len;
      }
      Serial.println(F("Left input read"));
    }
    if (right_previous == HIGH && right_current == LOW) {  // If right button pressed
      buttonPressBase();
      current_song++;
      songChanged = true;
      if (current_song > playlist_len) {
        current_song = 1;
      }
      Serial.println(F("Right input read"));
    }
    if (select_previous == HIGH && select_current == LOW) {  // If select button pressed
      buttonPressBase();
      if (isPlaying) {
        isPlaying = false;
        dfplayer.pause();
      } else {
        isPlaying = true;
        if(songChanged) {
          Serial.println(F("MP3 song playing"));
          songChanged = false;
          dfplayer.play(current_song);
        }
        dfplayer.start();
        Serial.println(dfplayer.readState());
      }
    }
    if (exit_previous == HIGH && exit_current == LOW) {  // If exit button pressed
      clicks++;
      return;
    }


    //song and artists name definition:
    switch (current_song) {
      case 1:
        songName = "Stateside";
        artistName = "PinkPantheress";
        break;
      case 2:
        songName = "Kill Bill";
        artistName = "SZA";
        break;
      case 3:
        songName = "Do it";
        artistName = "underscores";
        break;        
      case 4:
        songName = "360";
        artistName = "Charli XCX";
        break;        
      case 5:
        songName = "The Chain";
        artistName = "Fleetwood Mac";
        break;        
      case 6:
        songName = "Velvet Ring";
        artistName = "Big Thief";
        break;        
      case 7:
        songName = "Music Baby";
        artistName = "Jane Remover";
        break;        
      case 8:
        songName = "Dominoes";
        artistName = "Jungle";
        break;        
      case 9:
        songName = "greedy";
        artistName = "Tate McRae";
        break;        
      case 10:
        songName = "CRANK";
        artistName = "Slayyyter";
        break;        
      case 11:
        songName = "Dreamflasher";
        artistName = "Jane Remover";
        break;        
      case 12:
        songName = "Von dutch";
        artistName = "Charli XCX";
        break;        
      case 13:
        songName = "Sacrifice";
        artistName = "The Weeknd";
        break;        
      case 14:
        songName = "Tyler Interlude";
        artistName = "From Inspectah X";
        break;
      default:
        songName = "Do it";
        artistName = "underscores";
        break;
    }

    disp.clearDisplay();  // Refresh display

    //Song Name
    disp.setTextSize(1);
    disp.getTextBounds(songName, 0, 0, &cursorx1, &cursory1, &w, &h);
    int songX = (SCREEN_WIDTH - w) / 2;
    disp.setCursor(songX, 15);
    disp.print(songName);

    //Artist Name
    disp.setTextSize(1);
    disp.getTextBounds(artistName, 0, 0, &cursorx1, &cursory1, &w, &h);
    int artistX = (SCREEN_WIDTH - w) / 2;
    disp.setCursor(artistX, 25);
    disp.print(artistName);
    
    //Goback
    disp.drawBitmap(20, 43, previousBitmap, 17, 17, WHITE);
    //Play/pause
    if (isPlaying) {
      disp.drawBitmap(55, 43, pauseBitmap, 17, 17, WHITE);
    } else {
      disp.drawBitmap(55, 43, playBitmap, 17, 15, WHITE);
    }
    //skip
    disp.drawBitmap(90, 43, nextBitmap, 17, 17, WHITE);

    disp.display();

    left_previous = left_current;  // Set previous states
    right_previous = right_current;
    select_previous = select_current;
    exit_previous = exit_current;
  }
}