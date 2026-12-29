#include <Arduino.h>
#include <Adafruit_GFX.h>
#include <Adafruit_ST7789.h>
#include <SPI.h>

#include <TamagatchiTimerBG.h>

#define LCD_CS 10
#define LCD_RST 8
#define LCD_DC 9
#define LCD_BLK 3

#define START_BUTTON 42
#define TIMESET_BUTTON 41

#define LED_PIN 4



int startButtonState = LOW;
int timesetButtonState = LOW;

int stopwatchHR = 0;
int stopwatchMIN = 0;
int stopwatchSEC = 10;

bool stopwatchStart = false;
bool stopwatchComplete = false;

unsigned long lastMillis = 0;

char clockBuffer[9]; // 8 for clock and 1 for null terminator

Adafruit_ST7789 screen = Adafruit_ST7789(LCD_CS, LCD_DC, LCD_RST);

void setup() {
    int16_t x1, y1;
    uint16_t w, h;

    Serial.begin(115200);
    Serial.println("Running Tamagagochi Test!");

    pinMode(LCD_BLK, OUTPUT);
    analogWrite(LCD_BLK, 255);

    screen.init(240, 240);
    screen.setRotation(2);
    screen.fillScreen(ST77XX_WHITE);
    screen.drawRGBBitmap(0, 0, image_data, 240, 240);
    screen.setTextSize(3);
    screen.setTextColor(ST77XX_BLACK, ST77XX_WHITE);
    screen.getTextBounds("00:00:00", 0, 0, &x1, &y1, &w, &h);
    screen.setCursor(120 - (w/2), 60 - (h/2));
    screen.print("00:00:00");


    pinMode(LED_PIN, OUTPUT);
    pinMode(START_BUTTON, INPUT);
}

int lastStartButtonState = LOW;
int lastTimesetButtonState = LOW;


void loop() {
    startButtonState = digitalRead(START_BUTTON);
    timesetButtonState = digitalRead(TIMESET_BUTTON);


    int16_t x1, y1;
    uint16_t w, h;

    if (startButtonState == HIGH && lastStartButtonState == LOW) {
        digitalWrite(LED_PIN, HIGH);
        screen.fillScreen(ST77XX_WHITE);
        screen.drawRGBBitmap(0, 0, image_data, 240, 240);

        stopwatchStart = true;

        digitalWrite(LED_PIN, LOW);

        lastStartButtonState = HIGH;

    } else if (startButtonState == HIGH && lastStartButtonState == HIGH) {
        digitalWrite(LED_PIN, HIGH);
        stopwatchStart = false;
        stopwatchComplete = false;
        screen.fillScreen(ST77XX_WHITE);
        screen.drawRGBBitmap(0, 0, image_data, 240, 240);
        screen.getTextBounds(clockBuffer, 0, 0, &x1, &y1, &w, &h);
        screen.setCursor(120 - (w/2), 60 - (h/2));
        screen.print("00:00:00");

        stopwatchHR = 0;
        stopwatchMIN = 0;
        stopwatchSEC = 0;

        lastStartButtonState = LOW;
    }

    if (timesetButtonState == HIGH && stopwatchStart == false && stopwatchComplete == false) {
        stopwatchMIN += 10;

        if (stopwatchMIN >=60) {
            stopwatchMIN = 0;
            stopwatchHR++;
        }

        snprintf(clockBuffer, sizeof(clockBuffer), "%02d:%02d:%02d", stopwatchHR, stopwatchMIN, stopwatchSEC);

        screen.getTextBounds(clockBuffer, 0, 0, &x1, &y1, &w, &h);
        screen.setCursor(120 - (w/2), 60 - (h/2));
        screen.print(clockBuffer);

        delay(50);
    }

    if (stopwatchStart && millis() - lastMillis >= 1000) {
        lastMillis = millis();
        snprintf(clockBuffer, sizeof(clockBuffer), "%02d:%02d:%02d", stopwatchHR, stopwatchMIN, stopwatchSEC);

        screen.getTextBounds(clockBuffer, 0, 0, &x1, &y1, &w, &h);
        screen.setCursor(120 - (w/2), 60 - (h/2));
        screen.print(clockBuffer);

        if (stopwatchSEC == 0 && stopwatchMIN == 0 && stopwatchHR == 0){
            screen.fillScreen(ST77XX_WHITE);
            screen.drawRGBBitmap(0, 0, image_data, 240, 240);
            screen.getTextBounds("Time is up!", 0, 0, &x1, &y1, &w, &h);
            screen.setCursor(120 - (w/2), 60 - (h/2));
            screen.print("Time is up!");
            stopwatchComplete = true;
            stopwatchStart = false;
        }

        stopwatchSEC--;
        if (stopwatchSEC < 0) {
            stopwatchSEC = 59;
            stopwatchMIN--;
        }
        if (stopwatchMIN < 0) {
            stopwatchMIN = 59;
            stopwatchHR--;
        }

    }
}