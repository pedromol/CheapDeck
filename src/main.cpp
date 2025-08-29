#include <Arduino.h>
#include <TFT_eSPI.h>
#include "DeckScreen.h"
#include "BleKeyboard.h"

extern TFT_eSPI tft;

void setup() {
    Serial.begin(115200);
    delay(1000);
    Serial.println("Starting...");

    deckScreen.begin();
    bleKeyboard.begin();

    Serial.println("Ready! Pair with 'Cheap Deck'");
}

void loop() {
    deckScreen.update();
    delay(5);
}
