#include <Arduino.h>
#include <Adafruit_GFX.h>
#include <Adafruit_ST7789.h>
#include <SPI.h>

#define LCD_CS 10
#define LCD_RST 8
#define LCD_DC 9
#define LCD_BLK 3

#define START_BUTTON 42

#define LED_PIN 4



int buttonState = 0;

int stopwatchHR = 0;
int stopwatchMIN = 0;
int stopwatchSEC = 0;

bool stopwatchStart = false;

char clockBuffer[9]; // 8 for clock and 1 for null terminator

Adafruit_ST7789 screen = Adafruit_ST7789(LCD_CS, LCD_DC, LCD_RST);

void setup() {
    Serial.begin(115200);
    Serial.println("Running Tamagagochi Test!");

    pinMode(LCD_BLK, OUTPUT);
    analogWrite(LCD_BLK, 255);

    screen.init(240, 240);
    screen.setRotation(2);
    screen.fillScreen(ST77XX_WHITE);
    screen.setTextColor(ST77XX_BLACK, ST77XX_WHITE);
    screen.print("Screen Init Complete");


    pinMode(LED_PIN, OUTPUT);
    pinMode(START_BUTTON, INPUT);
}

int lastButtonState = LOW;

void loop() {
    buttonState = digitalRead(START_BUTTON);

    int16_t x1, y1;
    uint16_t w, h;

    if (buttonState == HIGH && lastButtonState == LOW) {
        digitalWrite(LED_PIN, HIGH);
        screen.fillScreen(ST77XX_WHITE);

        stopwatchStart = true;

        digitalWrite(LED_PIN, LOW);

        lastButtonState = HIGH;

    } else if (buttonState == HIGH && lastButtonState == HIGH) {
        digitalWrite(LED_PIN, HIGH);
        stopwatchStart = false;
        screen.fillScreen(ST77XX_WHITE);
        screen.setCursor(120 - (w/2), 120 - (h/2));
        screen.print("00:00:00");

        stopwatchHR = 0;
        stopwatchMIN = 0;
        stopwatchSEC = 0;

        lastButtonState = LOW;
    }

    if (stopwatchStart) {
        stopwatchSEC++;

        if (stopwatchSEC > 60) {
            stopwatchSEC = 0;
            stopwatchMIN++;
        }
        if (stopwatchMIN > 60) {
            stopwatchMIN = 0;
            stopwatchHR++;
        }

        snprintf(clockBuffer, sizeof(clockBuffer), "%02d:%02d:%02d", stopwatchHR, stopwatchMIN, stopwatchSEC);

        screen.getTextBounds(clockBuffer, 0, 0, &x1, &y1, &w, &h);
        screen.setCursor(120 - (w/2), 120 - (h/2));
        screen.print(clockBuffer);

        delay(1000);
    }
}