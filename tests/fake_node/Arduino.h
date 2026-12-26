// Just enough of Arduino to run the sketch on a computer. Time passes only in delay().
#pragma once
#include <math.h>
#include <stddef.h>
#include <stdint.h>
#include <string.h>

enum { LOW, HIGH, INPUT, OUTPUT, CHANGE = 4, D0 = 0, D6 = 6, D7 = 7 };
extern uint32_t fakeMs;
extern bool fakeClosed;
extern void (*fakeInterrupt)();
inline uint32_t millis() { return fakeMs; }
inline void delay(uint32_t ms) { fakeMs += ms; }
inline void pinMode(uint8_t, uint8_t) {}
inline int digitalRead(uint8_t pin) { return pin == D6 && fakeClosed ? LOW : HIGH; }
inline void attachInterrupt(uint8_t, void (*call)(), int) { fakeInterrupt = call; }
inline void noInterrupts() {}
inline void interrupts() {}
