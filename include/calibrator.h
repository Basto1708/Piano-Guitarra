#ifndef CALIBRATOR_H
#define CALIBRATOR_H

#include <stdint.h>

//Data structure for calibration measures
struct calibrationData
{
    int32_t sumX;
    int32_t sumY;
};

//Capture Direction return structure
struct directionResult
{
    int value;
    char axis;
};

struct calibrationResult
{
    int Xcenter;
    int Ycenter;
    directionResult right;
    directionResult left;
    directionResult up;
    directionResult down;
};


calibrationResult joystickCalibrator();
int axisPercentage(
    const calibrationResult& cal,
    const directionResult& pos,
    const directionResult& neg
);

#endif