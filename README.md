# CheapDeck - ESP32 Bluetooth Macro Keypad

A modern ESP32 project that creates a Bluetooth F-key macro keypad with a beautiful 2x2 touchscreen interface, specifically designed for **CYD (Cheap Yellow Display)** boards.

## Features

- **2x2 Grid Layout**: 4 buttons (F13-F16) with stunning game-themed icons
- **Bluetooth HID Keyboard**: Sends F-keys wirelessly to any paired device
- **Modern Touch Interface**: Beautiful icons for gaming peripherals (controller, keyboard, mouse, headset)
- **Visual Feedback**: Real-time connection status and key press animations
- **Auto-pairing**: Appears as "Cheap Deck" in Bluetooth settings
- **Game-Themed Icons**: Modern RGB-style icons with detailed graphics
- **CYD Optimized**: Designed specifically for Cheap Yellow Display boards
- **Serial Debug Console**: Built-in debug commands for testing and troubleshooting

## Hardware Requirements

- **CYD-2432W32R8** or **CYD-2432S028** (Cheap Yellow Display)
- ESP32-WROOM-32 based board
- ILI9341 TFT display (320x240 pixels)
- XPT2046 touch controller

## CYD Pin Configuration

The project is pre-configured for CYD boards with these pin mappings:

| Function | Pin | Description |
|----------|-----|-------------|
| TFT_MOSI | 13  | Display SPI Data |
| TFT_SCLK | 14  | Display SPI Clock |
| TFT_CS   | 15  | Display Chip Select |
| TFT_DC   | 2   | Display Data/Command |
| TFT_RST  | -1  | Display Reset (not used) |
| TFT_BL   | 21  | Backlight Control |
| TOUCH_CS | 33  | Touch Chip Select |
| TOUCH_CLK| 25  | Touch Clock |
| TOUCH_DIN| 32  | Touch Data In |
| TOUCH_DO | 39  | Touch Data Out |
| TOUCH_IRQ| 36  | Touch Interrupt |

## Display Configuration

- **Resolution**: 320x240 pixels (landscape mode)
- **Driver**: ILI9341
- **Touch**: XPT2046 resistive touchscreen
- **Backlight**: GPIO21 controlled
- **Orientation**: Landscape (rotation = 1)

## Usage

1. Upload firmware to CYD board
2. Power on device (backlight should turn on automatically)
3. Open Bluetooth settings on your computer/phone
4. Pair with "Cheap Deck"
5. Touch any F-key button on screen to send corresponding F13-F16 keypress
6. Watch for visual feedback and serial console confirmation

## Key Mapping & Icons

```
🎮 F13 (Controller)    ⌨️ F14 (RGB Keyboard)
🖱️ F15 (Wireless Mouse)  🎧 F16 (RGB Headset)
```

Each button features a detailed, colorful icon representing gaming peripherals:
- **F13**: Modern game controller with analog sticks and RGB elements
- **F14**: RGB mechanical keyboard with backlit strips
- **F15**: Wireless gaming mouse with RGB indicators
- **F16**: RGB gaming headset with boom microphone

## Visual Features

- **2x2 Grid Layout**: Optimized for CYD's 320x240 landscape orientation
- **Game-Themed Icons**: Detailed, colorful graphics for each F-key
- **Modern UI Design**: Rounded rectangles with gradient effects and RGB styling
- **Real-time BLE Status**: 
  - "B*" indicator with green dot when connected
  - Blue dot when waiting for connection
  - Red dot after connection timeout
- **Touch Feedback**: Yellow/white outline animation on key press
- **Selection Effects**: Magenta accent dots and cyan/blue borders
- **Connection Error Dialog**: Red warning when BLE is disconnected
- **Calibrated Touch**: Proper coordinate transformation for CYD touch controller

## How to Run

### Prerequisites
- **PlatformIO**: Install [PlatformIO Core](https://platformio.org/install/cli) or [PlatformIO IDE](https://platformio.org/platformio-ide)
- **ESP32 Board**: CYD-2432W32R8 or compatible CYD board
- **USB Cable**: For programming and power

### Quick Start

```bash
# Clone or download this project
cd CheapDeck

# Build and upload using PlatformIO CLI
pio run --target upload

# Monitor serial output for debugging
pio device monitor --baud 115200

# Or build only (without uploading)
pio run
```

### Alternative Configuration
If the default configuration doesn't work with your CYD board:

```bash
# Try the alternative configuration
cp platformio_alt.ini platformio.ini
pio run --target upload
```

### Using PlatformIO IDE
1. Open the project folder in PlatformIO IDE
2. Click the "Upload" button (→) in the toolbar
3. Open "Serial Monitor" to view debug output

### Troubleshooting Upload Issues
```bash
# List available serial ports
pio device list

# Upload with specific port (replace with your port)
pio run --target upload --upload-port /dev/ttyUSB0

# Clean build cache if needed
pio run --target clean
```

## CYD-Specific Features

1. **Automatic Backlight Control**: GPIO21 backlight is enabled on startup
2. **Touch Interface**: XPT2046 resistive touchscreen with default calibration
3. **Landscape Orientation**: Optimized 320x240 landscape layout
4. **Proper Pin Mapping**: All CYD pins correctly configured
5. **Touch Mapping**: Coordinate transformation for accurate touch detection

## Troubleshooting

### CYD-Specific Issues

1. **Black Screen**:
   - Check TFT_BL (GPIO21) connection
   - Verify power supply (5V recommended for CYD)

2. **Touch Not Working**:
   - Verify XPT2046 touch controller pins
   - Verify touch controller connections
   - Ensure TOUCH_CS (GPIO33) is properly connected

3. **Incorrect Touch Response**:
   - Check coordinate mapping and touch sensitivity
   - Verify touch controller is functioning properly

### General Issues

1. **No BLE Connection**:
   - Check if device appears in Bluetooth settings
   - Try restarting ESP32
   - Clear Bluetooth cache on host device

2. **Display Issues**:
   - Verify all TFT pin connections match CYD pinout
   - Check SPI frequency settings

## Debug Commands

The device provides a serial console interface for debugging. Connect at 115200 baud and use these commands:

```bash
# Available commands (type in serial monitor)
debug   # Show all available commands
info    # Display BLE service information
test    # Test BLE connection and send F13
f13     # Send F13 key manually
f16     # Send F16 key manually
clear   # Clear screen and force redraw
select  # Simulate F13 button selection
timeout # Clear current selection
```

## Customization

- **Touch Interface**: Adjust touch sensitivity and coordinate mapping in `handleTouch()`
- **Key Mappings**: Edit `fKeys[]` and `fKeyNames[]` arrays in `DeckScreen.cpp` (currently F13-F16)
- **Icons & Graphics**: Modify `drawGameIcon()` function for different icon designs
- **Colors & Layout**: Adjust color constants in `DeckScreen.h`
- **BLE Device Name**: Change "Cheap Deck" in `BleKeyboard.cpp`
- **Grid Size**: Modify grid layout (currently 2x2, requires icon and layout adjustments)

## Project Structure

```
CheapDeck/
├── include/
│   ├── BleKeyboard.h      # BLE HID keyboard interface & F-key definitions
│   └── DeckScreen.h       # Touch screen, UI management & color constants
├── src/
│   ├── main.cpp           # Application entry point & main loop
│   ├── BleKeyboard.cpp    # BLE keyboard implementation & HID reports
│   └── DeckScreen.cpp     # Screen rendering, touch handling & game icons
├── lib/                   # PlatformIO library directory (empty)
├── platformio.ini         # Main CYD build configuration
├── platformio_alt.ini     # Alternative CYD configurations for troubleshooting
└── README.md             # This documentation
```

## Dependencies

- **TFT_eSPI**: Display driver library (configured via build flags for CYD)
- **NimBLE-Arduino**: Bluetooth Low Energy HID stack (v1.4.0+)

These are automatically installed by PlatformIO from the `lib_deps` section.

## Technical Details

- **Platform**: ESP32 (Espressif32)
- **Framework**: Arduino
- **Display Driver**: ILI9341_2_DRIVER with HSPI
- **Touch Controller**: XPT2046 resistive touchscreen
- **BLE Stack**: NimBLE with HID keyboard profile
- **Memory**: Optimized for ESP32-WROOM-32 (4MB flash)

## CYD Board Variants Supported

- **CYD-2432W32R8**: ESP32-WROOM-32, 320x240 ILI9341, XPT2046 touch (primary target)
- **CYD-2432S028**: Similar pinout, may require `platformio_alt.ini` configuration

The project includes alternative configurations in `platformio_alt.ini` for different CYD variants and troubleshooting display issues.
