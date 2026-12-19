#include "pitchBend.h"

/*
This Array stores all note frequencies, 7 notes per octave and 5 octaves with 4 extra notes
to handle the pitch bends on the low and high ends of the array, those notes can't be 
played without bending

The formula to access each note is based on two factors each handled by a separate function:
  - The button read function returns the index of the note in an octave - note
  - The octave function returns the index of the octave - octave
Then the note is calculated using the formula:
  index = 2 + (octave - 2) * 7 + note
Octaves range from 2 to 6 so we need to subtract 2 from the octave to get an index
The 2 in the begining of the formula excludes the 2 padding notes in the beggining of the array
*/
static const int noteFrequency[39] = { // C D E F G A B
  55, 62, // A1 and B1 - Bend padding notes
  65, 73, 82, 87, 98, 110, 123, // Octave 2
  131, 147, 165, 175, 196, 220, 246, // Octave 3
  262, 294, 330, 350, 392, 440, 494, // Octave 4 - Base Octave
  523, 587, 659, 699, 784, 880, 988, // Octave 5
  1047, 1175, 1318, 1397, 1568, 1760, 1976, // Octave 6
  2093, 2349 // C7 and D7 - Bend padding notes  
};

/*
This function handles the final modulation of the frequency of a note
The function receives the reading of the y axis, which is used to progressively shift the frequency towards another note, the
current octave and the note index which are used to calculate the base note position in the note array writen above
The function returns the final frequency for a buzzer to play
*/
int pitchShiftHandler(int yRead, int currentOctave, int noteIdx) {
  int baseNoteIdx = 2 + (currentOctave - 2) * 7 + noteIdx;

  int baseNote = noteFrequency[baseNoteIdx];
  int maxBendDif = noteFrequency[baseNoteIdx + 2] - baseNote;
  int minBendDif = noteFrequency[baseNoteIdx - 2] - baseNote;

  if (yRead < 0) return (baseNote - yRead/100.0 * minBendDif);
  else return (baseNote + yRead/100.0 * maxBendDif);
}