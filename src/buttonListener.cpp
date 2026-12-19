#include "buttonListener.h"
#include "config.h"

int buttonListener() {
    for(int i = 0; i < 7; i++){
        if (!digitalRead(notePins[i])) return i; 
    }
    return -1;
}