#ifndef PRESSURE_SENSOR_H
#define PRESSURE_SENSOR_H

class PressureSensor {
public:
    virtual ~PressureSensor() {}
    virtual int getPressure() = 0;
};

#endif