# Collisin-Warning-demo
ESP32 collision warning system using an HC-SR04 sensor, median filtering, time-to-collision estimation and sensor-fault detection. Simulated in Wokwi.
# ESP32 Collision Warning System

A collision warning demo built with an ESP32 and an HC-SR04 ultrasonic sensor, simulated in Wokwi. It warns using both distance and estimated time to collision, and flags sensor faults instead of reporting "safe".

## Features
- Distance measurement with a 3-sample median filter
- Closing speed and time-to-collision estimation
- LED and buzzer warnings, timed with `millis()`
- Fault state after 5 consecutive invalid readings

## Components
| Component | ESP32 pin |
|---|---|
| HC-SR04 TRIG | GPIO 5 |
| HC-SR04 ECHO | GPIO 18 |
| Green LED (220 Ω) | GPIO 25 |
| Yellow LED (220 Ω) | GPIO 26 |
| Red LED (220 Ω) | GPIO 27 |
| Buzzer | GPIO 14 |

## Warning states
| State | Condition | Output |
|---|---|---|
| SAFE | None of the below | Green LED |
| CAUTION | ≤ 100 cm or time to collision ≤ 3 s | Yellow LED, slow beep |
| DANGER | ≤ 30 cm or time to collision ≤ 1.5 s | Red LED, fast beep |
| FAULT | No valid echo | Yellow and red alternate, low beep |

Time to collision is used only when the closing speed is above 10 cm/s.

## Run in Wokwi
1. Create a new ESP32 (Arduino) project on [wokwi.com](https://wokwi.com).
2. Copy `main.cpp` into `sketch.ino`.
3. Copy `diagram.json` into the `diagram.json` tab.
4. Press Play, click the sensor and change the distance.


The HC-SR04 ECHO pin outputs 5 V. Use a voltage divider before connecting it to the ESP32.


- Tested in simulation only
- Single forward-facing sensor
- Sudden jumps of the simulator slider can briefly raise the warning level

