#include <Arduino.h>
#include "octave.h"
#include "config.h"

static unsigned long octaverDelay = 0;

static const int octaves[4] = {2, 3, 5, 6};
const int BASE_OCTAVE = 4;

static const int OCTAVE_UP_SENS = 80;
static const int OCTAVE_DOWN_SENS = -80;
static const int OCTAVER_DELAY = 200;

/*
This function handles the changes on the octave depending on a joystick input.
The function receives the input of the X axis from which it decides the changes made to the
current octave, which is also passed as an argument
The function returns the updated octave constrained to the min and max octave
*/
int octaveUpdater(int xRead, int currentOctave) {
  if (millis() - octaverDelay >= OCTAVER_DELAY) {
    if (xRead >= OCTAVE_UP_SENS) {
      currentOctave += 1;
      octaverDelay = millis();
    }
    if (xRead <= OCTAVE_DOWN_SENS) {
      currentOctave -= 1;
      octaverDelay = millis();
    }
  }
  return constrain(currentOctave, octaves[0], octaves[3]);
}

/*
This function handles the display of the current octave via leds. When the current octave
is the base octave, both middle leds are lit up. Aside from that the leds are loit according
to the current octave (one octave down - one led left; one octave up - one led right and so on)
The function receives the current octave as an argument
The function is a void type function and has no return
*/
void octaveDisplay(int currentOctave) {
  if (currentOctave == BASE_OCTAVE) {
    digitalWrite(ledPins[1], HIGH);
    digitalWrite(ledPins[2], HIGH);
  } else {
    for (int i = 0; i < 4; i++) {
      digitalWrite(ledPins[i], octaves[i] == currentOctave);
    }
  }
}
