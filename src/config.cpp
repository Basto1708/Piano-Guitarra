#include <Arduino.h>
#include "config.h" 

// --- Pin Definitions --- //

// Buttons - C D E F G A B
const int notePins[7] = {6, 7, 8, 9, 10, 11, 12};

// Buzzer
const int buzzer = 13;

// Leds
const int ledPins[4] = {2, 3, 4, 5};

// Joystick Reads
const byte buttonPin = A2;    // Joystick Button Vibrato
const byte xPin = A1;    // X AXIS Octave
const byte yPin = A0; // Y AXIS pitchBend
