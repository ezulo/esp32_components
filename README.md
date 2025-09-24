# ESP32 Components

Author: [Eduardo Zuloaga](mailto:eduardo@ejz-software.com)

Drivers for simple appliances that can be plugged into ESP32 embedded projects via
[esp-idf](https://github.com/espressif/esp-idf)

This is just for personal source control and not really intended for public use, but it can be.

## Use

Create an esp-idf project and clone this into the `my_project/components/` directory, remove
components that are not needed, then import header files in project source.

## Manifest

- `buzzer`: Piezo Buzzer
    * Pinout (5V) to sound
    * Provides `listen()` function for multithreading
- `dpdt_relay`: DPDT Electromagnetic Relay
    * Pinout (5V) to energize
- `linear_actuator`: Linear Actuator
    * Pinout (5V) to activate
    * Pinout (5V) to change polarity (must be done via DPDT relay)
- `sg90_servo`: SG90 Servo
    * Pinout (PWM) for signal

