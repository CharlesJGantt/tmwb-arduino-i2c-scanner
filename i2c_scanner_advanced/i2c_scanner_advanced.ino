/*
 * I2C Scanner - Advanced Version with Device Identification
 *
 * Scans all 127 possible I2C addresses every 10 seconds and
 * cross-references found addresses against a lookup table of
 * common devices, printing a probable device name alongside
 * each address.
 *
 * No external libraries required - uses the built-in Wire.h library.
 *
 * Full guide: https://themakersworkbench.com/finding-i2c-device-addresses-arduino-i2c-scanner-guide
 * GitHub:     https://github.com/CharlesJGantt/tmwb-arduino-i2c-scanner
 *
 * The Maker's Workbench
 */

#include <Wire.h>

struct KnownDevice {
    byte address;
    const char* description;
};

const KnownDevice knownDevices[] = {
    {0x1E, "HMC5883L/QMC5883L Magnetometer"},
    {0x20, "PCF8574 I/O Expander (A0=A1=A2=0)"},
    {0x21, "PCF8574 I/O Expander (A0=1, A1=A2=0)"},
    {0x23, "BH1750 Light Sensor (ADDR=L)"},
    {0x27, "LCD Module with PCF8574 (A0=A1=A2=1)"},
    {0x3C, "SSD1306 OLED 128x64 (SA0=0)"},
    {0x3D, "SSD1306 OLED 128x64 (SA0=1)"},
    {0x3F, "LCD Module with PCF8574A (A0=A1=A2=1)"},
    {0x50, "AT24C32/AT24C256 EEPROM (A0=A1=A2=0)"},
    {0x57, "AT24C32/AT24C256 EEPROM (A0=A1=A2=1)"},
    {0x68, "DS3231 RTC or MPU6050 Gyro/Accel (AD0=0)"},
    {0x69, "MPU6050 Gyro/Accel (AD0=1)"},
    {0x76, "BME280 Environmental Sensor (SDO=0)"},
    {0x77, "BME280 Environmental Sensor (SDO=1)"}
};

const int numKnownDevices = sizeof(knownDevices) / sizeof(knownDevices[0]);

void setup() {
    Wire.begin();
    Serial.begin(9600);
    Serial.println("\nAdvanced I2C Scanner");
}

void loop() {
    byte error, address;
    int deviceCount = 0;

    Serial.println("Scanning for I2C devices...");

    for (address = 1; address < 127; address++) {
        Wire.beginTransmission(address);
        error = Wire.endTransmission();

        if (error == 0) {
            deviceCount++;

            Serial.print("Device found at address 0x");
            if (address < 16) Serial.print("0");
            Serial.print(address, HEX);

            bool identified = false;
            for (int i = 0; i < numKnownDevices; i++) {
                if (knownDevices[i].address == address) {
                    Serial.print(" - Possibly: ");
                    Serial.print(knownDevices[i].description);
                    identified = true;
                    break;
                }
            }

            if (!identified) Serial.print(" - Unknown device");
            Serial.println();

        } else if (error == 4) {
            Serial.print("Unknown error at address 0x");
            if (address < 16) Serial.print("0");
            Serial.println(address, HEX);
        }
    }

    if (deviceCount == 0) {
        Serial.println("No I2C devices found");
    } else {
        Serial.print("Found ");
        Serial.print(deviceCount);
        Serial.println(" device(s)");
    }

    Serial.println("\nScan finished. Next scan in 10 seconds...");
    Serial.println("-------------------------------------\n");
    delay(10000);
}
