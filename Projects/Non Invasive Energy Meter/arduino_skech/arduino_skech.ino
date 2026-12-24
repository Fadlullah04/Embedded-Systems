#include "EmonLib.h"
#include <Wire.h>

EnergyMonitor emon1;

// JHD-2X16-I2C native address in Proteus
const uint8_t LCD_ADDR = 0x3E;

const float assumedVoltage = 230.0; 
const int buzzerPin = 8; 
const float powerLimit = 1500.0; // Trigger alarm at 1500W

// --- Low-level I2C LCD helpers for JHD-2X16-I2C ---
void lcdCommand(uint8_t cmd) {
  Wire.beginTransmission(LCD_ADDR);
  Wire.write(0x80); // Control byte: Co = 1, RS = 0 (command)
  Wire.write(cmd);
  Wire.endTransmission();
}

void lcdData(uint8_t data) {
  Wire.beginTransmission(LCD_ADDR);
  Wire.write(0x40); // Control byte: Co = 0, RS = 1 (data)
  Wire.write(data);
  Wire.endTransmission();
}

void lcdInit() {
  Wire.begin();
  delay(50);
  lcdCommand(0x38); // Function set: 8-bit, 2 lines, 5x8 font
  delay(5);
  lcdCommand(0x0C); // Display ON, cursor OFF, blink OFF
  delay(5);
  lcdCommand(0x01); // Clear display
  delay(5);
  lcdCommand(0x06); // Entry mode: increment cursor, no shift
  delay(5);
}

void lcdClear() {
  lcdCommand(0x01);
  delay(5);
}

void lcdSetCursor(uint8_t col, uint8_t row) {
  uint8_t address = (row == 0) ? (0x80 + col) : (0xC0 + col);
  lcdCommand(address);
}

void lcdPrint(const char *str) {
  while (*str) {
    lcdData(*str++);
  }
}

void lcdPrint(double value, int decimals) {
  char buf[16];
  dtostrf(value, 0, decimals, buf);
  lcdPrint(buf);
}
// --------------------------------------------------

void setup() {
  Serial.begin(9600);
  
  pinMode(buzzerPin, OUTPUT);
  digitalWrite(buzzerPin, LOW);
  
  lcdInit();
  lcdSetCursor(0, 0);
  lcdPrint("Energy Monitor");
  delay(2000);
  lcdClear();

  emon1.current(0, 30.0); // Pin A0 (matches your schematic), Calibration 30
}

void loop() {
  double Irms = emon1.calcIrms(1480);
  double apparentPower = Irms * assumedVoltage;

  if (apparentPower > powerLimit) {
    digitalWrite(buzzerPin, HIGH);
    lcdSetCursor(0, 0);
    lcdPrint("! OVERLOAD !    "); 
    lcdSetCursor(0, 1);
    lcdPrint("Pwr: ");
    lcdPrint(apparentPower, 1);
    lcdPrint(" W   ");
  } else {
    digitalWrite(buzzerPin, LOW);
    lcdSetCursor(0, 0);
    lcdPrint("Irms: ");
    lcdPrint(Irms, 2);
    lcdPrint(" A    "); 
    lcdSetCursor(0, 1);
    lcdPrint("Pwr : ");
    lcdPrint(apparentPower, 1);
    lcdPrint(" W    ");
  }
  delay(1000); 
}
