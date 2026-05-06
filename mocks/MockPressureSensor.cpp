
#include "MockPressureSensor.h"

int MockPressureSensor::getPressure()  {
        return mock().actualCall("getPressure")
                     .returnValue()
                     .getIntValue();
    }