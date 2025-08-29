#include "BleKeyboard.h"

BleKeyboard bleKeyboard;

static const uint8_t hidReportDescriptor[] = {
    0x05, 0x01, 0x09, 0x06, 0xA1, 0x01, 0x85, 0x01,
    0x05, 0x07, 0x19, 0xE0, 0x29, 0xE7, 0x15, 0x00,
    0x25, 0x01, 0x75, 0x01, 0x95, 0x08, 0x81, 0x02,
    0x81, 0x01, 0x19, 0x00, 0x29, 0x65, 0x15, 0x00,
    0x25, 0x65, 0x75, 0x08, 0x95, 0x06, 0x81, 0x00,
    0x05, 0x08, 0x19, 0x01, 0x29, 0x05, 0x15, 0x00,
    0x25, 0x01, 0x75, 0x01, 0x95, 0x05, 0x91, 0x02,
    0x95, 0x01, 0x75, 0x03, 0x91, 0x01, 0xC0
};

class ServerCallbacks : public NimBLEServerCallbacks {
    void onConnect(NimBLEServer* pServer) {
        Serial.println("BLE: Connected");
        bleKeyboard.setConnected(true);
    }
    void onDisconnect(NimBLEServer* pServer) {
        Serial.println("BLE: Disconnected");
        bleKeyboard.setConnected(false);
        NimBLEDevice::startAdvertising();
    }
};

class InputCallbacks : public NimBLECharacteristicCallbacks {
    void onSubscribe(NimBLECharacteristic* pCharacteristic, ble_gap_conn_desc* desc, uint16_t subValue) {
        Serial.printf("BLE: Subscribed: %d\n", subValue);
    }
    void onUnsubscribe(NimBLECharacteristic* pCharacteristic, ble_gap_conn_desc* desc) {
        Serial.println("BLE: Unsubscribed");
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
    input = hid->inputReport(1);
    input->setCallbacks(new InputCallbacks());

    hid->manufacturer()->setValue("Espressif");
    hid->pnp(0x02, 0xe502, 0xa111, 0x0210);
    hid->hidInfo(0x00, 0x02);
    hid->reportMap((uint8_t*)hidReportDescriptor, sizeof(hidReportDescriptor));
    hid->startServices();

    NimBLEAdvertising* advertising = NimBLEDevice::getAdvertising();
    advertising->setAppearance(HID_KEYBOARD);
    advertising->addServiceUUID(hid->hidService()->getUUID());
    advertising->setMinPreferred(0x06);
    advertising->setMaxPreferred(0x12);
    advertising->setMinInterval(0x20);
    advertising->setMaxInterval(0x40);

    NimBLEService* deviceInfo = server->createService(NimBLEUUID((uint16_t)0x180A));
    NimBLECharacteristic* manufacturer = deviceInfo->createCharacteristic((uint16_t)0x2A29, NIMBLE_PROPERTY::READ);
    manufacturer->setValue("Cheap Deck");
    deviceInfo->start();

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

bool BleKeyboard::isConnected() {
    return connected;
}

void BleKeyboard::setConnected(bool state) {
    connected = state;
}

void BleKeyboard::printServiceInfo() {
    Serial.println("\n=== BLE INFO ===");
    if (!hid || !input) return;

    Serial.printf("HID UUID: %s\n", hid->hidService()->getUUID().toString().c_str());
    Serial.printf("Input UUID: %s\n", input->getUUID().toString().c_str());
    Serial.printf("Subscribers: %d\n", input->getSubscribedCount());

    auto server = NimBLEDevice::getServer();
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

    int subscribers = input->getSubscribedCount();
    if (subscribers == 0) {
        Serial.println("No subscribers");
        return;
    }

    Serial.printf("Subscribers: %d\n", subscribers);
    Serial.println("Testing F13...");
    sendKey(0x68);
    Serial.println("=== END ===\n");
}
