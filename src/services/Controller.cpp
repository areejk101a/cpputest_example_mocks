#include "services/Controller.h"

int Controller::checkSafety(PressureSensor* sensor) {
    return (sensor->getPressure() > 100) ? 1 : 0;
}