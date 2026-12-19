#include <Arduino.h>
#include "calibrator.h"
#include "config.h"

static const int CALIBRATION_SAMPLES = 100;
static const int WAITING_ZONE = 50;

/*
This function handles the readings of the joystick in any direction by collecting samples of the
joystick readings on its max range, then it averages both of the sums and calculates which one is
farther from the center position, that is the wanted reading (if the user follows the instructions)
The function receives the values of the center to detect when the joystick has left the standby 
position so it can start sampling values
The function returns a structure containing the max value of the reading and the axis it belongs to
*/
static directionResult captureDirection(int Xcenter, int Ycenter) {

    calibrationData sums = {};

    while (abs(analogRead(xPin) - Xcenter) <= WAITING_ZONE && abs(analogRead(yPin) - Ycenter) <= WAITING_ZONE) {} // Waits for joystick movement
    delay(1000);

    for (int i = 0; i < CALIBRATION_SAMPLES; i++) {
        sums.sumX += analogRead(xPin);
        sums.sumY += analogRead(yPin);
        Serial.print("Calibrating: ");
        Serial.print((i+1)*100/CALIBRATION_SAMPLES);
        Serial.print("%\r");
        delay(10);
    }
    
    directionResult result = {};

    if (abs(sums.sumX / CALIBRATION_SAMPLES - Xcenter) > abs(sums.sumY / CALIBRATION_SAMPLES - Ycenter)) {
        result.value = sums.sumX / CALIBRATION_SAMPLES;
        result.axis = 'x';
    }
    else {
        result.value = sums.sumY / CALIBRATION_SAMPLES;
        result.axis = 'y';
    }

    return result;
}

/*
This function applies the previous function to all direction readings calibrating the joystick completely
The function doesn't need any arguments as all the needed parameters/functions are created/called inside 
of the function
The function returns a structure containing the center data and four structures, each containing the max value
and axis of each direction reading (return of the previous function)
*/
calibrationResult joystickCalibrator() {

    calibrationResult cal = {};

    Serial.println("\n-- == INITIALIZING JOYSTICK CALIBRATION == --\n");
    delay(1000);

    // Center data measure
    Serial.println("DON'T TOUCH THE JOYSTICK");
    delay(1000);

    calibrationData center = {};

    for (int i = 0; i < CALIBRATION_SAMPLES; i++) {
        center.sumX += analogRead(xPin);
        center.sumY += analogRead(yPin);
        Serial.print("Calibrating: ");
        Serial.print((i+1)*100/CALIBRATION_SAMPLES);
        Serial.print("%\r");
        delay(10);
    }

    cal.Xcenter = center.sumX / CALIBRATION_SAMPLES;
    cal.Ycenter = center.sumY / CALIBRATION_SAMPLES;

    Serial.println("Center Data Registered\n");
    delay(1000);

    // Right data measure
    Serial.println("PUSH RIGHT AND HOLD");
    cal.right = captureDirection(cal.Xcenter, cal.Ycenter);
    Serial.println("Right Data Registered\n");
    delay(1000);

    // Left data measure
    Serial.println("PUSH LEFT AND HOLD");
    cal.left = captureDirection(cal.Xcenter, cal.Ycenter);
    Serial.println("Left Data Registered\n");
    delay(1000);

    // Top data measure
    Serial.println("PUSH UP AND HOLD");
    cal.up = captureDirection(cal.Xcenter, cal.Ycenter);  
    Serial.println("Up Data Registered\n");
    delay(1000);

    //Down data measure
    Serial.println("PUSH DOWN AND HOLD");
    cal.down = captureDirection(cal.Xcenter, cal.Ycenter);
    Serial.println("Down Data Registered");
    
    return cal;

}

/*
This function transforms the joystick analog readings into range percentages
The functions receives the calibration data from the previous function as an argument splited in 3 parts. The first
contains all of the calibration data, mainly to get the center data. The second has the data of the suposed positive axis
(When looking at a 2D graph, the right and top axis are the positive ones) and the third has de data of the suposed 
negative axis (When looking at a 2D graph, the left and bottom axis are the negative ones)
The function returns the percentage of the axis reading where the rest is 0%, full negative is -100% and full positive is 100%
*/
int axisPercentage(
    const calibrationResult& cal,
    const directionResult& pos,
    const directionResult& neg
)
{
    int pin;
    int center;
    if (pos.axis == 'x') {
        pin = xPin;
        center = cal.Xcenter;
    } else {
        pin = yPin;
        center = cal.Ycenter;
    }
    long delta = analogRead(pin) - center;
    long posSpan = pos.value - center;
    long negSpan = neg.value - center;

    long pct;
    if ((delta > 0) == (posSpan > 0)) pct = delta * 100 / posSpan;
    else pct = -(delta * 100 / negSpan);
    return constrain(pct, -100, 100);
}