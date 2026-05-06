#ifndef MOCK_PRESSURE_SENSOR_H
#define MOCK_PRESSURE_SENSOR_H

#include "interfaces/PressureSensor.h"
#include "CppUTestExt/MockSupport.h"

class MockPressureSensor : public PressureSensor {
public:
    int getPressure() override ;
};

#endif