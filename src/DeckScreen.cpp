#include "DeckScreen.h"
#include "BleKeyboard.h"

TFT_eSPI tft;
DeckScreen deckScreen;

const uint8_t fKeys[4] = {
    KEY_F13, KEY_F14, KEY_F15, KEY_F16
};

const char* fKeyNames[4] = {
    "F13", "F14", "F15", "F16"
};

void DeckScreen::drawGameIcon(int index, int x, int y, int w, int h, bool selected) {
    int centerX = x + w/2;
    int centerY = y + h/2;
    int iconSize = min(w, h) * 3 / 5;

    switch(index) {
        case 0: // 🎮 MODERN GAME CONTROLLER
            // Main controller body (dark gray)
            tft.fillRoundRect(centerX - iconSize/2, centerY - iconSize/4, iconSize, iconSize/2, 6, TFT_DARKGREY);

            // Left analog stick (red)
            tft.fillCircle(centerX - iconSize/3, centerY, 8, TFT_RED);
            tft.fillCircle(centerX - iconSize/3, centerY, 5, TFT_MAROON);

            // Right analog stick (blue)
            tft.fillCircle(centerX + iconSize/3, centerY, 8, TFT_BLUE);
            tft.fillCircle(centerX + iconSize/3, centerY, 5, TFT_NAVY);

            // D-pad (green cross)
            tft.fillRect(centerX - 4, centerY - iconSize/3, 8, iconSize/4, TFT_GREEN);
            tft.fillRect(centerX - iconSize/8, centerY - iconSize/3 - 4, iconSize/6, 8, TFT_GREEN);

            // Action buttons (yellow)
            tft.fillCircle(centerX + iconSize/6, centerY - iconSize/6, 4, TFT_YELLOW);
            tft.fillCircle(centerX + iconSize/6 + 8, centerY - iconSize/6 - 6, 4, TFT_YELLOW);
            break;

        case 1: // ⌨️ MODERN RGB KEYBOARD
            // Keyboard base (black)
            tft.fillRoundRect(centerX - iconSize/2, centerY - iconSize/3, iconSize, iconSize/2, 4, TFT_BLACK);

            // RGB light strips (colorful)
            tft.fillRect(centerX - iconSize/3, centerY - iconSize/6, iconSize/3, 3, TFT_RED);
            tft.fillRect(centerX - iconSize/3, centerY - iconSize/6 + 6, iconSize/3, 3, TFT_GREEN);
            tft.fillRect(centerX - iconSize/3, centerY - iconSize/6 + 12, iconSize/3, 3, TFT_BLUE);
            tft.fillRect(centerX - iconSize/3, centerY - iconSize/6 + 18, iconSize/3, 3, TFT_MAGENTA);

            // Key rows (white)
            for(int i = 0; i < 3; i++) {
                tft.drawFastHLine(centerX - iconSize/4, centerY + i*5, iconSize/2, TFT_WHITE);
            }
            break;

        case 2: // 🖱️ MODERN WIRELESS MOUSE
            // Mouse body (gradient effect with multiple colors)
            tft.fillRoundRect(centerX - iconSize/3, centerY - iconSize/4, iconSize*2/3, iconSize/2, 6, TFT_SILVER);

            // Left mouse button area (blue)
            tft.fillRoundRect(centerX - iconSize/3 + 3, centerY - iconSize/4 + 3, iconSize/4, iconSize/4, 3, TFT_BLUE);

            // Right mouse button area (red)
            tft.fillRoundRect(centerX + iconSize/6, centerY - iconSize/4 + 3, iconSize/4, iconSize/4, 3, TFT_RED);

            // Scroll wheel (black)
            tft.fillRect(centerX - 1, centerY - iconSize/8, 2, iconSize/6, TFT_BLACK);

            // Wireless indicator (green dot)
            tft.fillCircle(centerX, centerY - iconSize/4 - 3, 2, TFT_GREEN);

            // Mouse cable/antenna (orange)
            tft.drawLine(centerX + iconSize/6, centerY, centerX + iconSize/3, centerY + iconSize/4, TFT_ORANGE);
            break;

        case 3: // 🎧 MODERN RGB HEADSET
            // Headband with RGB effect
            tft.drawFastHLine(centerX - iconSize/2, centerY - iconSize/4, iconSize/6, TFT_RED);
            tft.drawFastHLine(centerX - iconSize/3, centerY - iconSize/4, iconSize/6, TFT_GREEN);
            tft.drawFastHLine(centerX - iconSize/6, centerY - iconSize/4, iconSize/6, TFT_BLUE);
            tft.drawFastHLine(centerX, centerY - iconSize/4, iconSize/6, TFT_MAGENTA);

            // Left ear cup (sleek design)
            tft.fillRoundRect(centerX - iconSize/2, centerY - iconSize/4, iconSize/4, iconSize/3, 3, TFT_BLACK);
            tft.fillRoundRect(centerX - iconSize/2 + 2, centerY - iconSize/4 + 2, iconSize/4 - 4, iconSize/3 - 4, 2, TFT_SILVER);

            // Right ear cup (sleek design)
            tft.fillRoundRect(centerX + iconSize/4, centerY - iconSize/4, iconSize/4, iconSize/3, 3, TFT_BLACK);
            tft.fillRoundRect(centerX + iconSize/4 + 2, centerY - iconSize/4 + 2, iconSize/4 - 4, iconSize/3 - 4, 2, TFT_SILVER);

            // Microphone boom with RGB tip
            tft.drawLine(centerX - iconSize/6, centerY + iconSize/6, centerX - iconSize/3, centerY + iconSize/4, TFT_SILVER);
            tft.fillCircle(centerX - iconSize/3, centerY + iconSize/4, 3, TFT_RED);
            break;
    }

    // Draw text label below icon (white for visibility)
    tft.setTextColor(TFT_WHITE);
    tft.setTextSize(1);
    tft.drawCentreString(fKeyNames[index], centerX, centerY + iconSize/3 + 8, 1);
}

DeckScreen::DeckScreen() : selectedItem(-1), needsRedraw(true), lastSelectionTime(0), hasSelection(false), lastBleStatus(false), bleErrorTime(0) {
    touch.pressed = false;
}

void DeckScreen::begin() {
    tft.init();
    tft.setRotation(1);
    pinMode(TFT_BL, OUTPUT);
    ledcSetup(0, 5000, 8);
    ledcAttachPin(TFT_BL, 0);
    ledcWrite(0, 255);
    tft.fillScreen(TFT_BLACK);

    // Initialize BLE status
    lastBleStatus = false;
    bleErrorTime = 0;

    #ifdef TOUCH_CS
    pinMode(TOUCH_CS, OUTPUT);
    digitalWrite(TOUCH_CS, HIGH);
    uint16_t calData[5] = {300, 3600, 300, 3600, 2};
    tft.setTouch(calData);
    #endif
}

void DeckScreen::update() {
    if (needsRedraw) {
        drawGrid();
        needsRedraw = false;
    }

    handleTouch();
    handleButtons();

    // Check BLE status and update header if changed
    bool currentBleStatus = bleKeyboard.isConnected();
    if (currentBleStatus != lastBleStatus) {
        drawHeader(); // Redraw header to update Bluetooth status
        lastBleStatus = currentBleStatus;
    }

    if (hasSelection && (millis() - lastSelectionTime > 500)) {
        hasSelection = false;
        selectedItem = -1;
        needsRedraw = true;
        Serial.println("Key selection cleared after 3 seconds");
    }
}

void DeckScreen::drawGrid() {
    tft.fillScreen(TFT_BLACK);
    drawHeader();

    int gridCols = 2;
    int gridRows = 2;
    int marginX = 20;
    int marginY = 10;
    int spacingX = 20;
    int spacingY = 20;

    int availableWidth = 320 - 2 * marginX;
    int gridHeight = gridRows * 80 + (gridRows - 1) * spacingY;
    int gridStartY = 40; // Start below header

    int itemWidth = (availableWidth - (gridCols - 1) * spacingX) / gridCols;
    int itemHeight = 80;

    for (int i = 0; i < 4; i++) {
        int row = i / gridCols;
        int col = i % gridCols;
        int x = marginX + col * (itemWidth + spacingX);
        int y = gridStartY + row * (itemHeight + spacingY);
        bool isSelected = (hasSelection && i == selectedItem);
        drawEnhancedKey(i, x, y, itemWidth, itemHeight, isSelected);
    }
}





void DeckScreen::drawHeader() {
    tft.fillRect(0, 0, 320, 30, TFT_BLACK);

    tft.setTextColor(TFT_WHITE);
    tft.setTextSize(3);
    tft.drawCentreString("CHEAP DECK", 160, 10, 1);

    drawBluetoothStatus();
}

void DeckScreen::drawBluetoothStatus() {
    int iconX = 290;
    int iconY = 8;

    // Clear previous icon area
    tft.fillRect(iconX - 5, iconY - 5, 30, 20, TFT_BLACK);

    bool isConnected = bleKeyboard.isConnected();
    uint16_t statusColor;

    // Update connection state tracking
    if (isConnected) {
        lastBleStatus = true;
        bleErrorTime = 0;
        statusColor = TFT_DARKGREEN;
    } else {
        if (lastBleStatus) {
            // Just disconnected, start error timer
            if (bleErrorTime == 0) {
                bleErrorTime = millis();
            }
            // Show error (red) after 10 seconds of being disconnected
            if (millis() - bleErrorTime > 10000) {
                statusColor = TFT_DARK_RED;
            } else {
                statusColor = TFT_DARK_BLUE; // Still waiting
            }
        } else {
            // Never connected, show waiting (blue)
            statusColor = TFT_DARK_BLUE;
        }
        lastBleStatus = false;
    }

    // Draw "B*" text
    tft.setTextColor(statusColor);
    tft.setTextSize(2);
    tft.drawString("B*", iconX, iconY, 2);

    // Draw status indicator circle
    tft.fillCircle(iconX + 20, iconY + 6, 3, statusColor);
}

void DeckScreen::drawEnhancedKey(int index, int x, int y, int w, int h, bool selected) {
    if (selected) {
        // Modern gradient background for selected buttons
        for (int dy = 0; dy < h; dy++) {
            uint16_t color = tft.color565(100 + dy/2, 80 + dy/3, 20 + dy/4);
            tft.drawFastHLine(x, y + dy, w, color);
        }
        tft.drawRoundRect(x-2, y-2, w+4, h+4, 8, TFT_CYAN);
        tft.drawRoundRect(x-1, y-1, w+2, h+2, 6, TFT_BLUE);
    } else {
        tft.fillRoundRect(x, y, w, h, 6, TFT_BLACK);
        tft.drawRoundRect(x, y, w, h, 6, TFT_DARKGREY);
        tft.drawRoundRect(x+1, y+1, w-2, h-2, 4, TFT_DARKGREY);
    }

    drawGameIcon(index, x, y, w, h, selected);

    if (selected) {
        // Modern accent dots
        tft.fillCircle(x + 10, y + 10, 3, TFT_MAGENTA);
        tft.fillCircle(x + w - 10, y + 10, 3, TFT_MAGENTA);
        tft.fillCircle(x + 10, y + h - 10, 3, TFT_MAGENTA);
        tft.fillCircle(x + w - 10, y + h - 10, 3, TFT_MAGENTA);
    }
}



void DeckScreen::drawKeyPressFeedback(int buttonIndex) {
    int gridCols = 2;
    int marginX = 20;
    int spacingX = 20;
    int itemWidth = (320 - 2 * marginX - spacingX) / gridCols;
    int gridStartY = 40;
    int spacingY = 20;
    int itemHeight = 80;

    int row = buttonIndex / gridCols;
    int col = buttonIndex % gridCols;
    int x = marginX + col * (itemWidth + spacingX);
    int y = gridStartY + row * (itemHeight + spacingY);

    tft.drawRoundRect(x-3, y-3, itemWidth+6, itemHeight+6, 8, TFT_YELLOW);
    tft.drawRoundRect(x-2, y-2, itemWidth+4, itemHeight+4, 6, TFT_WHITE);
    tft.fillCircle(x + itemWidth/2, y + itemHeight/2, 6, TFT_GREEN);
}

void DeckScreen::drawConnectionError() {
    tft.fillRect(50, 80, 220, 80, TFT_RED);
    tft.drawRoundRect(45, 75, 230, 90, 10, TFT_WHITE);

    tft.setTextColor(TFT_WHITE);
    tft.setTextSize(2);
    tft.drawCentreString("NOT CONNECTED", 160, 95, 1);

    tft.setTextColor(TFT_YELLOW);
    tft.setTextSize(1);
    tft.drawCentreString("Please pair device via Bluetooth", 160, 120, 1);
    tft.drawCentreString("Look for 'Cheap Deck'", 160, 135, 1);
}

bool DeckScreen::getTouchPoint() {
    #ifdef TOUCH_CS
    uint16_t rawTouchX, rawTouchY;
    bool pressed = tft.getTouch(&rawTouchX, &rawTouchY);
    if (pressed) {
        touch.pressed = true;
        touch.x = 320 - rawTouchX;
        touch.y = rawTouchY;
        touch.x = constrain(touch.x, 0, 319);
        touch.y = constrain(touch.y, 0, 239);
        return true;
    }
    #endif
    touch.pressed = false;
    return false;
}

void DeckScreen::handleTouch() {
    static unsigned long lastTouch = 0;
    if (millis() - lastTouch < 200) return;

    uint16_t touchX, touchY;
    bool touched = tft.getTouch(&touchX, &touchY);
    if (!touched) return;

    Serial.printf("Touch: X=%d, Y=%d\n", touchX, touchY);

    int tempX = touchX;
    int tempY = touchY;
    touchX = 320 - tempX;
    touchY = tempY;

    Serial.printf("Transformed: X=%d, Y=%d\n", touchX, touchY);

    int buttonIndex = -1;

    int marginX = 20;
    int spacingX = 20;
    int itemWidth = (320 - 2 * marginX - spacingX) / 2;
    int gridStartY = 40;
    int spacingY = 20;
    int itemHeight = 80;

    if (touchX >= marginX && touchX < marginX + itemWidth && touchY >= gridStartY && touchY < gridStartY + itemHeight) buttonIndex = 0;
    else if (touchX >= marginX + itemWidth + spacingX && touchX < marginX + 2*itemWidth + spacingX && touchY >= gridStartY && touchY < gridStartY + itemHeight) buttonIndex = 1;
    else if (touchX >= marginX && touchX < marginX + itemWidth && touchY >= gridStartY + itemHeight + spacingY && touchY < gridStartY + 2*itemHeight + spacingY) buttonIndex = 2;
    else if (touchX >= marginX + itemWidth + spacingX && touchX < marginX + 2*itemWidth + spacingX && touchY >= gridStartY + itemHeight + spacingY && touchY < gridStartY + 2*itemHeight + spacingY) buttonIndex = 3;

    if (buttonIndex >= 0) {
        Serial.printf("Button: F%d\n", buttonIndex + 13);

        if (selectedItem != buttonIndex) {
            selectedItem = buttonIndex;
            lastSelectionTime = millis();
            hasSelection = true;
            needsRedraw = true;
        }

        bool isBleConnected = bleKeyboard.isConnected();
        Serial.printf("BLE: %s\n", isBleConnected ? "Connected" : "Disconnected");

        if (isBleConnected) {
            drawKeyPressFeedback(buttonIndex);
            Serial.printf("Sending F%d\n", buttonIndex + 13);
            bleKeyboard.sendKey(fKeys[buttonIndex]);
            delay(150);
            needsRedraw = true;
        } else {
            Serial.println("BLE not connected");
            drawConnectionError();
            delay(1000);
            needsRedraw = true;
        }

        lastTouch = millis();
    } else {
        Serial.printf("Touch outside: X=%d, Y=%d\n", touchX, touchY);
    }
}

void DeckScreen::handleButtons() {
    if (Serial.available()) {
        String command = Serial.readStringUntil('\n');
        command.trim();

        if (command == "debug" || command == "d") {
            Serial.println("\n=== DEBUG MENU ===");
            Serial.println("Commands: info, test, f13, f16, select, timeout, clear");
            Serial.println("=== END DEBUG MENU ===\n");
        }
        else if (command == "info" || command == "i") {
            bleKeyboard.printServiceInfo();
        }
        else if (command == "test" || command == "t") {
            bleKeyboard.testConnection();
        }
        else if (command == "f13") {
            Serial.println("Sending F13...");
            bleKeyboard.sendKey(0x68);
        }
        else if (command == "f16") {
            Serial.println("Sending F16...");
            bleKeyboard.sendKey(0x6B);
        }
        else if (command == "clear" || command == "c") {
            tft.fillScreen(TFT_BLACK);
            needsRedraw = true;
        }
        else if (command == "select" || command == "s") {
            Serial.println("Selecting F13...");
            selectedItem = 0;
            lastSelectionTime = millis();
            hasSelection = true;
            needsRedraw = true;
        }
        else if (command == "timeout") {
            Serial.println("Clearing selection...");
            hasSelection = false;
            selectedItem = -1;
            needsRedraw = true;
        }
        else if (command.length() > 0) {
            Serial.printf("Unknown: '%s'\n", command.c_str());
            Serial.println("Type 'debug' for commands");
        }
    }
}



