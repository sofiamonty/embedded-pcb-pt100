/*
  This code is for reading a temperature with the PT100 and showing it on a LCD

  created 18.09.2025
  by Maileen Schwenk

*/

//#include <Wire.h>

#include <SPI.h>

#include <Adafruit_MAX31865.h>

#include "rgb_lcd.h"

rgb_lcd lcd;

const int colorR = 255;
const int colorG = 0;
const int colorB = 0;

// Use software SPI: CS, DI, DO, CLK
Adafruit_MAX31865 thermo = Adafruit_MAX31865(10, 11, 12, 13);

// =======================
// === Pin Configuration ===
// =======================
// Choose any available GPIO pins for software SPI
#define CS_PIN 10 //19
#define SCK_PIN 13 //18
#define MISO_PIN 11 //17
#define MOSI_PIN 12 //20

// The value of the Rref resistor. Use 430.0 for PT100 and 4300.0 for PT1000
#define RREF      430.0
// The 'nominal' 0-degrees-C resistance of the sensor
// 100.0 for PT100, 1000.0 for PT1000
#define RNOMINAL  100.0

//opcodes
#define WREN  6
#define WRDI  4
#define RDSR  5
#define WRSR  1
#define READ  3
#define WRITE 2

int ledPin = 2;      // select the pin for the LED

void setup() {

  pinMode(ledPin, OUTPUT);

  Serial.begin(115200);
  Serial.println("Adafruit MAX31865 PT100 Sensor Test!");
  thermo.begin(MAX31865_4WIRE);  // set to 2WIRE or 4WIRE as necessary

  //LCD
  // set up the LCD's number of columns and rows:
    lcd.begin(16, 2);

    //lcd.setRGB(colorR, colorG, colorB);

    // Print a message to the LCD.
    lcd.print("hello, world!");

    delay(1000);
 
}

float tempoffset = 1.0; //offset for calibrating the temperature

void loop() {

  uint16_t rtd = thermo.readRTD();//get the temperature value

  //writing temperature value to lcd
  lcd.setCursor(0, 0);
  lcd.print("Temperature: ");
  lcd.setCursor(0, 1);
  lcd.print((thermo.temperature(RNOMINAL, RREF)-tempoffset));
  lcd.print(" ");
  lcd.print(char(0xDF));
  lcd.print("C");

  digitalWrite(ledPin, !digitalRead(ledPin)); //toggles the led

  delay (500); //delay of 500ms for reading the display and 1 Hz frequency for led

}   