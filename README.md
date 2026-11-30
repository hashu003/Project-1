# Project 1

Basic C++ and Arduino UNO R4 WiFi hardware control tests. I built this to understand how to work with pins, timing, and bitwise operations before moving on to sensors and motors.

## What I built
- Direct pin state toggling and timing delays without blocking the main loop
- Bitwise flag packing in C++ to store multiple states inside a single byte
- Serial monitor debugging at 9600 baud

## Hardware & Tools
- Arduino UNO R4 WiFi
- C++ (Arduino IDE)

## Why this matters
When building robotics or sensor systems, `delay()` freezes the whole board and wastes memory. Practicing non-blocking timing and bit manipulation here made it much easier to write the sweeping radar loop in Project 2.

## Photos
![Board setup](setup.jpg)
![Serial output](output.png)

## How to run
1. Open the `.ino` file in Arduino IDE.
2. Select `Arduino UNO R4 WiFi` and your COM port.
3. Upload and open Serial Monitor at `9600` baud.
