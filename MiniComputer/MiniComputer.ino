/*

  Operating system
*/

#include <RTClib.h>  // Include libraries

#include <DHT.h>
#include <DHT_U.h>

#include <Adafruit_SSD1306.h>
#include "DFRobotDFPlayerMini.h"
#include "home_screen.h"
#include "musicicons.h"
#include "images.h"
#include "breakout.h"
#include "blackjack.h"

Adafruit_SSD1306 disp(128, 64);  // Define display & sensors
//DHT dht(39, DHT11);
RTC_DS1307 rtc;
DFRobotDFPlayerMini dfplayer;
HardwareSerial mp3Serial(2);

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64

#define LEFT 5 // Buttons
#define RIGHT 22
#define SELECT 23
#define EXIT 18

#define FLASHLIGHT 32  // Output devices
#define AUDIO 13

uint8_t left_current;  // Current & previous states of LEFT
uint8_t left_previous;

uint8_t right_current;  // Current & previous states of RIGHT
uint8_t right_previous;

uint8_t select_current;  // Current & previous states of SELECT
uint8_t select_previous;

uint8_t exit_current;  // Current & previous states of EXIT
uint8_t exit_previous;

const unsigned char icon[] PROGMEM = {  // Program icon - a laptop
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x7f, 0xff, 0xf8, 0x00, 0x40, 0x00, 0x08,
  0x00, 0x5f, 0xff, 0xe8, 0x00, 0x50, 0x00, 0x28, 0x00, 0x57, 0xfe, 0x28, 0x00, 0x50, 0x00, 0x28,
  0x00, 0x57, 0x80, 0x28, 0x00, 0x50, 0x00, 0x28, 0x00, 0x57, 0xf0, 0x28, 0x00, 0x50, 0x00, 0x28,
  0x00, 0x5f, 0xc0, 0x28, 0x00, 0x40, 0x7f, 0xe8, 0x00, 0x7f, 0x80, 0x08, 0x00, 0x80, 0x7f, 0xf8,
  0x01, 0x95, 0x00, 0x08, 0x06, 0x2a, 0xaa, 0x10, 0x0c, 0x55, 0x54, 0x60, 0x10, 0x00, 0x00, 0xc0,
  0x20, 0x1f, 0x83, 0x00, 0x7f, 0xff, 0xfe, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00
};

const unsigned char heart_bmp[] PROGMEM = {
  0x00, 0x00, 0x00, 0x00, 0x03, 0xF8, 0x1F, 0xC0, 0x07, 0xFE, 0x7F, 0xE0,
  0x0F, 0xFF, 0xFF, 0xF0, 0x1F, 0xFF, 0xFF, 0xF8, 0x1F, 0xFF, 0xFF, 0xF8,
  0x3F, 0xFF, 0xFF, 0xFC, 0x3F, 0xFF, 0xFF, 0xFC, 0x3F, 0xFF, 0xFF, 0xFC,
  0x3F, 0xFF, 0xFF, 0xFC, 0x3F, 0xFF, 0xFF, 0xFC, 0x3F, 0x07, 0x77, 0x7C,
  0x3F, 0xDF, 0x72, 0x7C, 0x1F, 0xDC, 0x15, 0x78, 0x1F, 0xDF, 0x77, 0x78,
  0x1F, 0xDF, 0x77, 0x78, 0x0F, 0xFF, 0xFF, 0xF0, 0x07, 0xFF, 0xFF, 0xE0,
  0x07, 0xFF, 0xFF, 0xE0, 0x03, 0xFF, 0xFF, 0xC0, 0x01, 0xFF, 0xFF, 0x80,
  0x00, 0xFF, 0xFF, 0x00, 0x00, 0x7F, 0xFE, 0x00, 0x00, 0x3F, 0xFC, 0x00,
  0x00, 0x1F, 0xF8, 0x00, 0x00, 0x07, 0xE0, 0x00, 0x00, 0x03, 0xC0, 0x00,
  0x00, 0x01, 0x80, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00
};

bool flashlight = false, audio = true, beep = true;
uint8_t volume = 15;  // Settings
uint8_t speed = 1;                                                            // Music playback speed

void buttonPressBase() {  // Place this function at the start of every button click event
  clicks++;
  if (beep && audio) {     
    tone(AUDIO, 300, 40);  
  }                        
}

//digitalWrite() & pinMode() combined
void digitalWriteAndPinMode(uint8_t pin, uint8_t val) {
  pinMode(pin, OUTPUT);
  digitalWrite(pin, val);
}

void setup() {
  Serial.begin(115200);
  mp3Serial.begin(9600, SERIAL_8N1, 16, 17);
  dfplayer.begin(mp3Serial, true, true);
  Serial.println(F("MP3 player setup"));
  dfplayer.volume(15);
  Serial.println(F("Hello bruh"));
  pinMode(LEFT, INPUT_PULLUP);  // Setup buttons
  digitalWriteAndPinMode(12, LOW); // Since the components attach directly to the board, extra code is required for powering them
  pinMode(RIGHT, INPUT_PULLUP);
  digitalWriteAndPinMode(19, LOW);
  pinMode(SELECT, INPUT_PULLUP);
  //digitalWriteAndPinMode(23, LOW);
  pinMode(EXIT, INPUT_PULLUP);
  //digitalWriteAndPinMode(EXIT + 2, LOW);

  pinMode(FLASHLIGHT, OUTPUT);  // Setup flashlight
  //digitalWriteAndPinMode(FLASHLIGHT + 1, LOW);
  pinMode(AUDIO, OUTPUT);  // Setup audio
  //digitalWriteAndPinMode(27, LOW);

  //digitalWriteAndPinMode(18, LOW);  // Setup RTC
  //digitalWriteAndPinMode(19, HIGH);
  Wire.begin(27, 26);
  rtc.begin();
  disp.begin(SSD1306_SWITCHCAPVCC, 0x3c);  // Begin communication with display

  /*
  dht.begin();  // Setup DHT
  digitalWriteAndPinMode(37, HIGH);
  digitalWriteAndPinMode(35, LOW);
  */

  //rtc.adjust(DateTime(2026, 9, 4, 14, 24, 0)); // Set date & time on RTC. Uncomment this, upload this sketch, comment this again, then upload 1 last time

  disp.setTextColor(WHITE);  // Set text color and size
  disp.setTextSize(1.5);
  disp.setCursor(0, 0);
  disp.setRotation(2);  // The display is placed upside-down, so this makes everything display upside-down

  disp.clearDisplay();  // Bootup screen
  disp.setCursor(0, 10);
  disp.println(F("Welcome to the computer"));
  disp.setTextSize(1);
  disp.println(F("September 2, 2026"));
  disp.drawBitmap(47, 31, heart_bmp, 32, 32, WHITE);  // The laptop icon
  disp.display();
  tone(AUDIO, 400, 100);
  tone(AUDIO, 300, 100);
  tone(AUDIO, 400, 100);
  tone(AUDIO, 300, 100);
  delay(2100);

  left_previous = digitalRead(LEFT);
  right_previous = digitalRead(RIGHT);
  select_previous = digitalRead(SELECT);
  exit_previous = digitalRead(EXIT);
}

void loop() {
  home_screen_loop();  // See home_screen.ino
}