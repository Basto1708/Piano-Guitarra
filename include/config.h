#ifndef CONFIG_H
#define CONFIG_H

#include <Arduino.h>

// --- Pin Declarations --- //
// "extern" = this exists, the actual values live in config.cpp

// Buttons
extern const int notePins[7];

// Buzzer
extern const int buzzer;

// Leds
extern const int ledPins[4];

// Joystick Reads
extern const byte buttonPin;    // Joystick Button Vibrato
extern const byte xPin;    // X AXIS Octave
extern const byte yPin; // Y AXIS Pitch Bend

#endif
