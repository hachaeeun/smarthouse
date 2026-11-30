#include <Arduino.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>

const uint8_t TRIG_PIN = 2;
const uint8_t ECHO_PIN = 3;
const uint8_t BUZZER_PIN = 6;

LiquidCrystal_I2C lcd(0x3F, 16, 2);

enum class State { NoEcho, Hello, Stop, Alarm };
State currentState = State::NoEcho;

void setup() {
    pinMode(TRIG_PIN, OUTPUT);
    digitalWrite(TRIG_PIN, LOW);
    pinMode(ECHO_PIN, INPUT);
    pinMode(BUZZER_PIN, OUTPUT);
    digitalWrite(BUZZER_PIN, LOW);
    Serial.begin(9600);

    lcd.init();
    lcd.clear();
    lcd.backlight();
}

void loop() {
    digitalWrite(TRIG_PIN, HIGH);
    delayMicroseconds(20);
    digitalWrite(TRIG_PIN, LOW);

    const unsigned long echoUs = pulseIn(ECHO_PIN, HIGH, 30000UL);
    State nextState = State::NoEcho;

    if (echoUs == 0) {
        Serial.println(F("No echo"));
    } else {
        const float distanceCm = echoUs * 0.0343f / 2.0f;
        Serial.print(distanceCm, 2);
        Serial.print(F(" cm -> "));

        if (distanceCm <= 8.0f) {
            nextState = State::Alarm;
            Serial.println(F("ALARM"));
        } else if (distanceCm <= 14.0f) {
            nextState = State::Stop;
            Serial.println(F("STOP"));
        } else {
            nextState = State::Hello;
            Serial.println(F("HELLO"));
        }
    }

if (nextState != currentState) {
    if (nextState == State::Alarm) {
        tone(BUZZER_PIN, 1000);
    } else {
        noTone(BUZZER_PIN);
    }

    const bool wasStop = currentState == State::Stop ||
                         currentState == State::Alarm;
    const bool showStop = nextState == State::Stop ||
                          nextState == State::Alarm;

    if (wasStop != showStop || !showStop) {
        lcd.setCursor(0, 0);

        if (showStop) {
            lcd.print("STOP ");
        } else if (nextState == State::Hello) {
            lcd.print("HELLO");
        } else {
            lcd.print("     ");
        }
    }

    currentState = nextState;
}

    delay(250);
}