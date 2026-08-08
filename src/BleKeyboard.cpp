#include "BleKeyboard.h"

BleKeyboard bleKeyboard;

static const uint8_t hidReportDescriptor[] = {
    // Keyboard (Report ID 1)
    0x05, 0x01,                    // Usage Page (Generic Desktop)
    0x09, 0x06,                    // Usage (Keyboard)
    0xA1, 0x01,                    // Collection (Application)
    0x85, 0x01,                    //   Report ID (1)
    0x05, 0x07,                    //   Usage Page (Keyboard/Keypad)
    0x19, 0xE0,                    //   Usage Minimum (Keyboard LeftControl)
    0x29, 0xE7,                    //   Usage Maximum (Keyboard Right GUI)
    0x15, 0x00,                    //   Logical Minimum (0)
    0x25, 0x01,                    //   Logical Maximum (1)
    0x75, 0x01,                    //   Report Size (1)
    0x95, 0x08,                    //   Report Count (8)
    0x81, 0x02,                    //   Input (Data,Var,Abs)
    0x81, 0x01,                    //   Input (Const,Array,Abs) - reserved
    0x19, 0x00,                    //   Usage Minimum (0)
    0x29, 0x65,                    //   Usage Maximum (101)
    0x15, 0x00,                    //   Logical Minimum (0)
    0x25, 0x65,                    //   Logical Maximum (101)
    0x75, 0x08,                    //   Report Size (8)
    0x95, 0x06,                    //   Report Count (6)
    0x81, 0x00,                    //   Input (Data,Array,Abs)
    0x05, 0x08,                    //   Usage Page (LEDs)
    0x19, 0x01,                    //   Usage Minimum (Num Lock)
    0x29, 0x05,                    //   Usage Maximum (Kana)
    0x15, 0x00,                    //   Logical Minimum (0)
    0x25, 0x01,                    //   Logical Maximum (1)
    0x75, 0x01,                    //   Report Size (1)
    0x95, 0x05,                    //   Report Count (5)
    0x91, 0x02,                    //   Output (Data,Var,Abs)
    0x95, 0x01,                    //   Report Count (1)
    0x75, 0x03,                    //   Report Size (3)
    0x91, 0x01,                    //   Output (Const,Array,Abs) - padding
    0xC0,                          // End Collection

    // Consumer Control (Report ID 2)
    0x05, 0x0C,                    // Usage Page (Consumer)
    0x09, 0x01,                    // Usage (Consumer Control)
    0xA1, 0x01,                    // Collection (Application)
    0x85, 0x02,                    //   Report ID (2)
    0x15, 0x00,                    //   Logical Minimum (0)
    0x26, 0x9C, 0x02,              //   Logical Maximum (0x029C)
    0x75, 0x10,                    //   Report Size (16)
    0x95, 0x01,                    //   Report Count (1)
    0x09, 0x00,                    //   Usage (Unassigned)
    0x81, 0x00,                    //   Input (Data,Array,Abs)
    0xC0                           // End Collection
};

class ServerCallbacks : public NimBLEServerCallbacks {
    void onConnect(NimBLEServer* pServer, NimBLEConnInfo& connInfo) {
        Serial.println("BLE: Connected");
        bleKeyboard.setConnected(true);
    }
    void onDisconnect(NimBLEServer* pServer, NimBLEConnInfo& connInfo, int reason) {
        Serial.println("BLE: Disconnected");
        bleKeyboard.setConnected(false);
        NimBLEDevice::startAdvertising();
    }
};

class InputCallbacks : public NimBLECharacteristicCallbacks {
    void onSubscribe(NimBLECharacteristic* pCharacteristic, NimBLEConnInfo& connInfo, uint16_t subValue) {
        if (subValue == 0) {
            Serial.println("BLE: Unsubscribed");
        } else {
            Serial.printf("BLE: Subscribed: %d\n", subValue);
        }
    }
};

void BleKeyboard::begin() {
    Serial.println("BLE: Initializing...");
    NimBLEDevice::init("Cheap Deck");
    NimBLEDevice::setSecurityAuth(BLE_SM_PAIR_AUTHREQ_BOND);
    NimBLEDevice::setSecurityIOCap(BLE_HS_IO_NO_INPUT_OUTPUT);

    NimBLEServer* server = NimBLEDevice::createServer();
    server->setCallbacks(new ServerCallbacks());

    hid = new NimBLEHIDDevice(server);
    input = hid->getInputReport(1);
    consumerInput = hid->getInputReport(2);
    input->setCallbacks(new InputCallbacks());

    hid->setManufacturer("Espressif");
    hid->setPnp(0x02, 0xe502, 0xa111, 0x0210);
    hid->setHidInfo(0x00, 0x02);
    hid->setReportMap((uint8_t*)hidReportDescriptor, sizeof(hidReportDescriptor));

    NimBLEAdvertising* advertising = NimBLEDevice::getAdvertising();
    advertising->setAppearance(HID_KEYBOARD);
    advertising->addServiceUUID(hid->getHidService()->getUUID());
    advertising->setPreferredParams(0x06, 0x12);
    advertising->setMinInterval(0x20);
    advertising->setMaxInterval(0x40);

    NimBLEService* deviceInfo = server->createService(NimBLEUUID((uint16_t)0x180A));
    NimBLECharacteristic* manufacturer = deviceInfo->createCharacteristic((uint16_t)0x2A29, NIMBLE_PROPERTY::READ);
    manufacturer->setValue("Cheap Deck");

    advertising->start();
    Serial.println("BLE: Ready");
}

void BleKeyboard::sendKey(uint8_t key) {
    if (!connected || !input || (key < 0x3A || key > 0x45) && (key < 0x68 || key > 0x6B)) return;

    int fKeyNum;
    if (key >= 0x3A && key <= 0x45) {
        fKeyNum = key - 0x3A + 1;  // F1-F12
    } else if (key >= 0x68 && key <= 0x6B) {
        fKeyNum = key - 0x68 + 13; // F13-F16
    } else {
        fKeyNum = 0; // Unknown
    }
    Serial.printf("BLE: Sending F%d\n", fKeyNum);

    uint8_t report[8] = {0};
    report[2] = key;

    input->setValue(report, 8);
    input->notify();
    delay(50);

    memset(report, 0, sizeof(report));
    input->setValue(report, 8);
    input->notify();
    delay(10);
}

void BleKeyboard::sendConsumer(uint16_t usage) {
    if (!connected || !consumerInput) return;

    uint8_t report[2] = { (uint8_t)(usage & 0xFF), (uint8_t)((usage >> 8) & 0xFF) };
    consumerInput->setValue(report, 2);
    consumerInput->notify();
    delay(50);

    report[0] = 0x00;
    report[1] = 0x00;
    consumerInput->setValue(report, 2);
    consumerInput->notify();
    delay(10);
}

bool BleKeyboard::isConnected() {
    return connected;
}

void BleKeyboard::setConnected(bool state) {
    connected = state;
}

void BleKeyboard::printServiceInfo() {
    Serial.println("\n=== BLE INFO ===");
    if (!hid || !input) return;

    auto server = NimBLEDevice::getServer();
    Serial.printf("HID UUID: %s\n", hid->getHidService()->getUUID().toString().c_str());
    Serial.printf("Input UUID: %s\n", input->getUUID().toString().c_str());
    Serial.printf("Subscribers: %d\n", server->getConnectedCount());
    if (server) {
        Serial.printf("Connected: %s\n", server->getConnectedCount() > 0 ? "YES" : "NO");
        Serial.printf("Advertising: %s\n", server->getAdvertising()->isAdvertising() ? "YES" : "NO");
    }
    Serial.printf("Address: %s\n", NimBLEDevice::getAddress().toString().c_str());
    Serial.println("=== END ===\n");
}

void BleKeyboard::testConnection() {
    Serial.println("\n=== TEST ===");
    if (!connected) {
        Serial.println("Not connected");
        return;
    }
    Serial.println("Connected");

    if (!input) return;

    int subscribers = NimBLEDevice::getServer()->getConnectedCount();
    if (subscribers == 0) {
        Serial.println("No subscribers");
        return;
    }

    Serial.printf("Subscribers: %d\n", subscribers);
    Serial.println("Testing F13...");
    sendKey(0x68);
    Serial.println("=== END ===\n");
}
