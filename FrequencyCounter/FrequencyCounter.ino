// Arduino Uno. Select a LiquidCrystal_I2C library with init() support.
#include <Wire.h>
#include <LiquidCrystal_I2C.h>

LiquidCrystal_I2C lcd(0x27, 16, 2);
const byte inputPin = 2;
const uint32_t timeoutUs = 2000000UL;
volatile uint32_t lastEdgeUs = 0;
volatile uint32_t periodUs = 0;
volatile bool haveEdge = false;

void measureFrequency() {
    uint32_t now = micros();
    if (haveEdge) {
        uint32_t delta = now - lastEdgeUs;
        periodUs = delta < timeoutUs ? delta : 0;
    }
    lastEdgeUs = now;
    haveEdge = true;
}

void setup() {
    lcd.init();
    lcd.backlight();
    lcd.print("Frequency");
    pinMode(inputPin, INPUT);
    attachInterrupt(digitalPinToInterrupt(inputPin), measureFrequency, RISING);
}

void loop() {
    // Snapshot the shared 32-bit values atomically on the 8-bit AVR.
    noInterrupts();
    if (haveEdge && micros() - lastEdgeUs >= timeoutUs) {
        haveEdge = false;
        periodUs = 0;
    }
    uint32_t interval = periodUs;
    interrupts();

    lcd.setCursor(0, 1);
    if (interval > 1000000UL) {
        lcd.print("<1 Hz     ");
    } else if (interval) {
        lcd.print(1000000UL / interval);
        lcd.print(" Hz      ");
    } else {
        lcd.print("Waiting...      ");
    }
    delay(250);
}
