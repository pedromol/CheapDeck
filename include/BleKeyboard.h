#ifndef BLE_KEYBOARD_H
#define BLE_KEYBOARD_H

#include <NimBLEDevice.h>
#include <NimBLEServer.h>
#include <NimBLEUtils.h>
#include <NimBLEHIDDevice.h>

#define KEY_F1  0x3A
#define KEY_F2  0x3B
#define KEY_F3  0x3C
#define KEY_F4  0x3D
#define KEY_F5  0x3E
#define KEY_F6  0x3F
#define KEY_F7  0x40
#define KEY_F8  0x41
#define KEY_F9  0x42
#define KEY_F10 0x43
#define KEY_F11 0x44
#define KEY_F12 0x45
#define KEY_F13 0x68
#define KEY_F14 0x69
#define KEY_F15 0x6A
#define KEY_F16 0x6B

class BleKeyboard {
private:
    NimBLEHIDDevice* hid;
    NimBLECharacteristic* input;
    bool connected;

public:
    void begin();
    void sendKey(uint8_t key);
    bool isConnected();
    void setConnected(bool state);
    void printServiceInfo();
    void testConnection();
};

extern BleKeyboard bleKeyboard;

#endif
