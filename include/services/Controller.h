#ifndef CONTROLLER_H
#define CONTROLLER_H

#include "interfaces/PressureSensor.h"

class Controller {
public:
    int checkSafety(PressureSensor* sensor);
};

#endif