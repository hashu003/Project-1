#include "Arduino_LED_Matrix.h"

ArduinoLEDMatrix matrix;

// 12x8 matrix = 96 LEDs packed into 3 x 32-bit integers
uint32_t currentGen[3] = {0, 0, 0};
uint32_t nextGen[3]    = {0, 0, 0};

// History buffers to detect 2-frame oscillating blinkers and static locks
uint32_t history1[3] = {0, 0, 0};
uint32_t history2[3] = {0, 0, 0};
uint8_t stuckCounter = 0;

inline uint8_t getCell(const uint32_t buf[3], int8_t col, int8_t row) {
  col = (col + 12) % 12;
  row = (row + 8) % 8;
  uint8_t bitIndex = (row * 12) + col;
  return (buf[bitIndex >> 5] >> (bitIndex & 0x1F)) & 0x01;
}

inline void setCell(uint32_t buf[3], int8_t col, int8_t row, uint8_t state) {
  col = (col + 12) % 12;
  row = (row + 8) % 8;
  uint8_t bitIndex = (row * 12) + col;
  uint8_t wordIdx  = bitIndex >> 5;
  uint8_t offset   = bitIndex & 0x1F;

  if (state) {
    buf[wordIdx] |= ((uint32_t)1 << offset);
  } else {
    buf[wordIdx] &= ~((uint32_t)1 << offset);
  }
}

uint8_t countNeighbors(const uint32_t buf[3], int8_t col, int8_t row) {
  uint8_t count = 0;
  for (int8_t dy = -1; dy <= 1; dy++) {
    for (int8_t dx = -1; dx <= 1; dx++) {
      if (dx == 0 && dy == 0) continue;
      count += getCell(buf, col + dx, row + dy);
    }
  }
  return count;
}

void stepGeneration() {
  nextGen[0] = 0;
  nextGen[1] = 0;
  nextGen[2] = 0;

  for (int8_t row = 0; row < 8; row++) {
    for (int8_t col = 0; col < 12; col++) {
      uint8_t alive = getCell(currentGen, col, row);
      uint8_t neighbors = countNeighbors(currentGen, col, row);

      if (alive && (neighbors == 2 || neighbors == 3)) {
        setCell(nextGen, col, row, 1);
      } else if (!alive && neighbors == 3) {
        setCell(nextGen, col, row, 1);
      }
    }
  }

  currentGen[0] = nextGen[0];
  currentGen[1] = nextGen[1];
  currentGen[2] = nextGen[2];
}

// Starts with a neat "Glider" moving shape, plus a couple of live cells
void seedGlider() {
  currentGen[0] = 0;
  currentGen[1] = 0;
  currentGen[2] = 0;

  // Glider pattern:
  //  . * .
  //  . . *
  //  * * *
  setCell(currentGen, 1, 0, 1);
  setCell(currentGen, 2, 1, 1);
  setCell(currentGen, 0, 2, 1);
  setCell(currentGen, 1, 2, 1);
  setCell(currentGen, 2, 2, 1);

  // Extra cells to cause interesting collisions
  setCell(currentGen, 8, 4, 1);
  setCell(currentGen, 8, 5, 1);
  setCell(currentGen, 9, 5, 1);
}

void seedRandom() {
  currentGen[0] = 0;
  currentGen[1] = 0;
  currentGen[2] = 0;

  randomSeed(analogRead(A0));
  for (int8_t row = 0; row < 8; row++) {
    for (int8_t col = 0; col < 12; col++) {
      if (random(0, 100) < 30) {
        setCell(currentGen, col, row, 1);
      }
    }
  }
}

void setup() {
  matrix.begin();
  seedGlider(); // Start with the clean moving glider
}

bool framesMatch(const uint32_t a[3], const uint32_t b[3]) {
  return (a[0] == b[0] && a[1] == b[1] && a[2] == b[2]);
}

void loop() {
  matrix.loadFrame(currentGen);

  // 1. Check if all lights died
  if (currentGen[0] == 0 && currentGen[1] == 0 && currentGen[2] == 0) {
    delay(500);
    seedRandom();
    return;
  }

  // 2. Check if locked completely static OR looping back and forth (like a blinker)
  if (framesMatch(currentGen, history1) || framesMatch(currentGen, history2)) {
    stuckCounter++;
    if (stuckCounter > 6) { // If stuck in a loop for 6 steps, restart
      delay(600);
      seedRandom();
      stuckCounter = 0;
      return;
    }
  } else {
    stuckCounter = 0;
  }

  // Update history
  history2[0] = history1[0];
  history2[1] = history1[1];
  history2[2] = history1[2];

  history1[0] = currentGen[0];
  history1[1] = currentGen[1];
  history1[2] = currentGen[2];

  stepGeneration();

  // Speed set to 250 ms so you can watch each step clearly
  delay(250);
}
