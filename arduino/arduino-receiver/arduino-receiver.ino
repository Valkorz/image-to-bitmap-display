#include <SPI.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <math.h>

#define SCREEN_WIDTH 128  // OLED display width, in pixels
#define SCREEN_HEIGHT 64  // OLED display height, in pixels

// Declaration for SSD1306 display connected using I2C
// #define OLED_RESET -1  // Reset pin # (or -1 if sharing Arduino reset pin)
#define SCREEN_ADDRESS 0x3C
// Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

// Declaration for SSD1306 display connected using software SPI:
#define OLED_MOSI   9
#define OLED_CLK   10
#define OLED_DC    11
#define OLED_CS    12
#define OLED_RESET 13
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, OLED_MOSI, OLED_CLK, OLED_DC, OLED_RESET, OLED_CS);

// const unsigned char bitmap [] PROGMEM = {
// 	0x0f, 0xff, 0x70, 0x7f, 0x7f, 0x81, 0xbf, 0xfd, 0xbf, 0xfd, 0xbf, 0xfb, 0xbf, 0xfb, 0xbf, 0xf7, 
// 	0xdf, 0xef, 0xdf, 0xef, 0xdf, 0xf7, 0xdf, 0x3b, 0xdc, 0xdd, 0xdb, 0xee, 0xc7, 0xf6, 0xff, 0xf8
// };

//Piezo pins
const int pin_pz01 = 4, pin_pz02 = 5, pin_pz03 = 6, pin_pz04 = 7, pin_pz05 = 8; 
volatile int time_pz01, time_pz02, time_pz03, time_pz04; 
volatile int speed_detection = 0.0;
//The distance of each piezo sensor
const int PZ_DISTANCE_CM = 5;
int incomingByte = 0;


void setup() {
  Serial.begin(9600);

  // initialize the OLED object
  if (!display.begin(SSD1306_SWITCHCAPVCC, SCREEN_ADDRESS)) {
    Serial.println(F("SSD1306 allocation failed"));
    for (;;)
      ;  // Don't proceed, loop forever
  }

  // Uncomment this if you are using SPI
  //if(!display.begin(SSD1306_SWITCHCAPVCC)) {
  //  Serial.println(F("SSD1306 allocation failed"));
  //  for(;;); // Don't proceed, loop forever
  //}

  // Clear the buffer.
  display.clearDisplay();

// display.clearDisplay();
// display.setTextSize(1);
// display.setTextColor(WHITE);
// display.setCursor(0,0);
// display.println("Triangle");
// display.drawTriangle(30, 15, 0, 60, 60, 60, WHITE);
// display.display();
// delay(2000);

// display.clearDisplay();
// display.setTextSize(1);
// display.setTextColor(WHITE);
// display.setCursor(0,0);
// display.println("Filled Triangle");
// display.fillTriangle(30, 15, 0, 60, 60, 60, WHITE);
// display.display();
// delay(2000);

// Clear the buffer.
  display.clearDisplay();

  // Display bitmap
  // display.drawBitmap(0, 0, bitmap, 16, 16, WHITE);
  // display.display();

  display.setTextColor(WHITE);
  display.setCursor(0, 24);
  display.setTextSize(3);
  display.println(calculateSpeedReading());
  display.display();
  delay(2000);
  display.clearDisplay();
}

void loop() {
  if (Serial.available() > 0) {

    incomingByte = Serial.read();


    // say what you got:

    Serial.print("I received: ");

    display.setTextColor(WHITE);
    display.setCursor(0, 24);
    display.setTextSize(3);
    display.println(incomingByte);
    display.display();
    delay(200);
    display.clearDisplay();
    // Serial.println(incomingByte, DEC);
  }

  //Activation time for piezo 1
  time_pz01 = (digitalRead(pin_pz01) == HIGH)? (int)floor(millis()/1000) : time_pz01;
  //Activation time for piezo 2
  time_pz02 = (digitalRead(pin_pz02) == HIGH)? (int)floor(millis()/1000) : time_pz02;
  //Activation time for piezo 3
  time_pz03 = (digitalRead(pin_pz03) == HIGH)? (int)floor(millis()/1000) : time_pz03;
  //Activation time for piezo 4
  time_pz04 = (digitalRead(pin_pz04) == HIGH)? (int)floor(millis()/1000) : time_pz04;
}

int calculateSpeedReading(){
  int t_0 = (int)floor(millis()/1000);
  return t_0;
}
