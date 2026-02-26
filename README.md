# Arduino I2C Scanner

Two ready-to-upload Arduino sketches for finding the addresses of I2C devices on your bus. Stop guessing addresses and stop digging through datasheets — scan the bus directly and get the answer in seconds.

This repository accompanies the full guide on The Maker's Workbench:
**[Finding I2C Device Addresses: The Arduino I2C Scanner Guide](https://themakersworkbench.com/finding-i2c-device-addresses-arduino-i2c-scanner-guide)**

## Sketches

### `i2c_scanner/` — Basic I2C Scanner

A minimal scanner that queries every address from 0x01 to 0x7E and prints any that respond. Scans every 5 seconds. This is all most people need for day-to-day I2C work.

**Example output:**
```
I2C Scanner
Scanning...
I2C device found at address 0x27  !
I2C device found at address 0x3C  !
Done.
```

### `i2c_scanner_advanced/` — Advanced Scanner with Device Identification

Runs the same scan but cross-references found addresses against a built-in lookup table of common I2C devices, printing a probable device name next to each address. Scans every 10 seconds.

**Example output:**
```
Advanced I2C Scanner
Scanning for I2C devices...
Device found at address 0x27 - Possibly: LCD Module with PCF8574 (A0=A1=A2=1)
Device found at address 0x3C - Possibly: SSD1306 OLED 128x64 (SA0=0)
Found 2 device(s)

Scan finished. Next scan in 10 seconds...
-------------------------------------
```

The lookup table includes 14 common devices. Add your own entries to the `knownDevices[]` array to build a personalized reference.

## How to Use

1. Open either `.ino` file in the Arduino IDE.
2. Select your board and port.
3. Upload the sketch.
4. Open the Serial Monitor at **9600 baud**.
5. Take the reported address and plug it into your library's initialization call.

No external libraries are required — both sketches use only the built-in `Wire.h` library.

## Wiring

![Wiring diagram showing an Arduino Uno connected to an I2C OLED display via SDA on A4, SCL on A5, VCC on 5V, and GND on GND](https://github.com/user-attachments/assets/5baca7f8-0e4e-4133-af54-1a7414eb57ed)

| I2C Signal | Arduino Uno / Nano | Arduino Mega | ESP32   |
|------------|-------------------|-------------|---------|
| SDA        | A4                | Pin 20      | GPIO21  |
| SCL        | A5                | Pin 21      | GPIO22  |
| VCC        | 3.3V or 5V*       | 3.3V or 5V* | 3.3V    |
| GND        | GND               | GND         | GND     |

\*Check your module's datasheet before connecting to 5V. Many modern sensors and displays run on 3.3V logic and can be damaged by 5V.

**ESP8266 (NodeMCU / Wemos D1 Mini):** SDA = D2 (GPIO4), SCL = D1 (GPIO5). Initialize with `Wire.begin(4, 5);`

**Arduino Due:** Default `Wire` uses pins 20/21. Second port available via `Wire1`.

To scan multiple devices at once, connect all SDA lines together, all SCL lines together, and share a common GND.

## Recommended Hardware

These are the components used in the full guide. Any I2C-capable Arduino board will work.

| Component | Notes | Amazon | Temu |
|-----------|-------|--------|------|
| Arduino Uno | Or any I2C-capable board (Nano, Mega, ESP32) | [Amazon Link](https://amzn.to/4tUwm1b) | [Temu Link](https://temu.to/k/p5583km24vk) |
| Breadboard | For connecting I2C devices during scanning | [Amazon Link](https://amzn.to/4ucObsP) | [Temu Link](https://temu.to/k/pguop8kzzg2) |
| Jumper Wires | Male-to-male for breadboard connections | [Amazon Link](https://amzn.to/4tXcH0A) | [Temu Link](https://temu.to/k/pgzmldy5spe) |
| SSD1306 OLED Display | A common I2C device to test the scanner with | [Amazon Link](https://amzn.to/3N1Ky88) | [Temu Link](https://temu.to/k/pif1q95iof5) |

## Common I2C Addresses

| Device | Common Addresses | Notes |
|--------|-----------------|-------|
| LCD Display (PCF8574 backpack) | 0x27, 0x3F | Depends on A0-A2 solder jumpers |
| OLED SSD1306 | 0x3C, 0x3D | Depends on SA0/D/C pin state |
| MPU6050 Gyro/Accel | 0x68, 0x69 | Depends on AD0 pin state |
| BME280 Environmental | 0x76, 0x77 | Depends on SDO pin state |
| BH1750 Light Sensor | 0x23, 0x5C | Depends on ADDR pin state |
| DS3231 RTC | 0x68 | Fixed address |
| AT24C32 EEPROM | 0x50-0x57 | Depends on A0-A2 pins |
| HMC5883L Magnetometer | 0x1E | Fixed address |
| PCF8574 I/O Expander | 0x20-0x27 | Depends on A0-A2 pins |

## Troubleshooting

If the scanner finds no devices:

1. **Check your wiring** — Confirm SDA and SCL are on the correct pins for your board.
2. **Check power** — Make sure VCC is connected and the module's power LED is on.
3. **Check pull-up resistors** — Add 4.7k ohm resistors between SDA/SCL and VCC if your module doesn't have them built in.
4. **Try shorter wires** — Long jumper wires can cause signal issues.
5. **Slow down the clock** — Add `Wire.setClock(10000);` after `Wire.begin();` to drop to 10 kHz for noisy or long-wire setups.

See the [full troubleshooting section](https://themakersworkbench.com/finding-i2c-device-addresses-arduino-i2c-scanner-guide) in the guide for more detail.

## Full Guide

For a complete walkthrough of how I2C addressing works, board-specific wiring notes, using found addresses in your project code, and advanced techniques like multiplexing with the TCA9548A, read the full article:

**[Finding I2C Device Addresses: The Arduino I2C Scanner Guide](https://themakersworkbench.com/finding-i2c-device-addresses-arduino-i2c-scanner-guide)** on [The Maker's Workbench](https://themakersworkbench.com)

## License

MIT License. See [LICENSE](LICENSE) for details.
