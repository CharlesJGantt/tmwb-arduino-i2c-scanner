/*
 * I2C Scanner - Basic Version
 *
 * Scans all 127 possible I2C addresses every 5 seconds and prints
 * any that respond. Upload this sketch and open the Serial Monitor
 * at 9600 baud to see results.
 *
 * No external libraries required - uses the built-in Wire.h library.
 *
 * Full guide: https://themakersworkbench.com/finding-i2c-device-addresses-arduino-i2c-scanner-guide
 * GitHub:     https://github.com/CharlesJGantt/tmwb-arduino-i2c-scanner
 *
 * The Maker's Workbench
 */

#include <Wire.h>

void setup() {
    Wire.begin();
    Serial.begin(9600);
    // Do NOT use while(!Serial) here on Uno or Nano - it will hang.
    // while(!Serial) is only needed on boards with native USB (Leonardo, Micro).
    Serial.println("\nI2C Scanner");
}

void loop() {
    byte error, address;
    int deviceCount = 0;

    Serial.println("Scanning...");

    for (address = 1; address < 127; address++) {
        // Attempt a write to each address.
        // A return value of 0 means the device acknowledged (ACK).
        Wire.beginTransmission(address);
        error = Wire.endTransmission();

        if (error == 0) {
            Serial.print("I2C device found at address 0x");
            if (address < 16) Serial.print("0");
            Serial.print(address, HEX);
            Serial.println("  !");
            deviceCount++;
        } else if (error == 4) {
            Serial.print("Unknown error at address 0x");
            if (address < 16) Serial.print("0");
            Serial.println(address, HEX);
        }
    }

    if (deviceCount == 0) {
        Serial.println("No I2C devices found\n");
    } else {
        Serial.println("Done.\n");
    }

    delay(5000);
}
