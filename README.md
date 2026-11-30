# Project 1

Conway's Game of Life running on the built-in 12x8 LED matrix of the Arduino UNO R4 WiFi. Instead of using a standard 2D array, the entire 96-LED grid is bit-packed directly into three 32-bit integers (`uint32_t[3]`) to match the hardware frame buffer format of `ArduinoLEDMatrix`.

## How it works
- **Bitwise Grid Storage:** Each cell is read and modified using bit shifts (`>> 5`, `& 0x1F`) across three 32-bit words, taking only 12 bytes of RAM per frame.
- **Toroidal Wrap-Around:** Edges wrap around horizontally and vertically (`(col + 12) % 12`, `(row + 8) % 8`) so moving patterns like gliders travel continuously across the matrix without hitting a wall.
- **Deadlock & Oscillator Reset:** Tracks the previous two frames (`history1`, `history2`). If all cells die out or get stuck in a static block or 2-frame blinker loop for more than 6 steps, the board reseeds randomly using floating analog noise from `A0`.

## Hardware & Libraries
- Arduino UNO R4 WiFi (onboard 12x8 LED matrix, no external wiring needed)
- `Arduino_LED_Matrix.h`

## Photos
https://github.com/hashu003/Project-1/blob/5ef4dd12ac6ff7be6753306ebcfc90ce00b1d3e2/video_20261130_201302.mp4

## How to run
1. Open `game_of_life_matrix.ino` in the Arduino IDE.
2. Select `Arduino UNO R4 WiFi` under **Tools > Board** and choose your COM port.
3. Upload the sketch. It starts with a glider collision seed and automatically reseeds whenever the simulation stabilizes.
