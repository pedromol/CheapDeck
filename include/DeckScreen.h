#ifndef DECK_SCREEN_H
#define DECK_SCREEN_H

#include <TFT_eSPI.h>

#define TFT_PRIMARY       0xFFFF
#define TFT_SECONDARY     0xCB76
#define TFT_SUCCESS       0x07E0
#define TFT_WARNING       0xFD20
#define TFT_ERROR         0xF800
#define TFT_DARK_BLUE     0x0011
#define TFT_DARK_GREEN    0x0320
#define TFT_DARK_RED      0x8000

struct TouchPoint {
    bool pressed;
    int x, y;
};

class DeckScreen {
private:
    TouchPoint touch;
    int selectedItem;
    bool needsRedraw;
    unsigned long lastSelectionTime;
    bool hasSelection;
    bool lastBleStatus;
    unsigned long bleErrorTime;
    TFT_eSPI tft;

public:
    void drawGrid();
    void drawEnhancedKey(int index, int x, int y, int w, int h, bool selected);
    void drawGameIcon(int index, int x, int y, int w, int h, bool selected);
    void drawHeader();
    void drawBluetoothStatus();
    void handleTouch();
    void drawKeyPressFeedback(int buttonIndex);
    void drawConnectionError();
    void handleButtons();
    bool getTouchPoint();
    DeckScreen();
    void begin();
    void update();
};

extern DeckScreen deckScreen;

#endif
