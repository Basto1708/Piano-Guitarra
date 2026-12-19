#include <Arduino.h>
#include "pitchBend.h"
#include "octave.h"
#include "config.h"
#include "calibrator.h"
#include "buttonListener.h"

calibrationResult cal;
int currentOctave = BASE_OCTAVE;

static const int JOYSTICK_DEADZONE = 5;

// --- Setup --- //
void setup() {
  //PinModes
  for(int i = 0; i < 7; i++){
    pinMode(notePins[i], INPUT_PULLUP); 
  }

  pinMode(buzzer, OUTPUT);
  
  for (int i = 0; i < 4; i++) {
    pinMode(ledPins[i], OUTPUT);
  }

  //Serial Monitor Setup
  Serial.begin(9600);
  delay(3000);
  cal = joystickCalibrator();

}

// --- Loop --- //
void loop() {
  // Joysticker Percentage Updaters
  int hP = axisPercentage(cal, cal.right, cal.left);
  int vP = axisPercentage(cal, cal.up, cal.down);

  // Joystick Deadzone Checkers - Correct possible acidental twitches in the joystick
  if (abs(vP) < JOYSTICK_DEADZONE) vP = 0;
  if (abs(hP) < JOYSTICK_DEADZONE) hP = 0;

  // Data Gather
  int noteIdx = buttonListener();
  currentOctave = octaveUpdater(hP, currentOctave);

  // Note Player
  if (noteIdx == -1) {
    noTone(buzzer);
  } else {
    int frequency = pitchShiftHandler(vP, currentOctave, noteIdx);
    tone(buzzer, frequency);
  }

  // Octaver Displayer
  octaveDisplay(currentOctave);
}
