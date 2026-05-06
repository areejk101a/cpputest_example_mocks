#include "CppUTest/TestHarness.h"
#include "CppUTestExt/MockSupport.h"

#include "services/Controller.h"
#include "MockPressureSensor.h"

TEST_GROUP(ControllerTest) {
    
    MockPressureSensor mockSensor;
    Controller controller;

    void setup() override
    {
        
    }
    void teardown() override {
        mock().clear();
    }
};

TEST(ControllerTest, DangerWhenPressureIsHigh) {
    
    // mock().expectOneCall("getPressure").andReturnValue(150);
    mock().expectNCalls(1,"getPressure").andReturnValue(150);

    int result = controller.checkSafety(&mockSensor);

    LONGS_EQUAL(1, result);
    mock().checkExpectations();
}

TEST(ControllerTest, SafeWhenPressureIsLow) {

    // mock().expectOneCall("getPressure").andReturnValue(150);
    mock().expectNCalls(1,"getPressure").andReturnValue(50);

    int result = controller.checkSafety(&mockSensor);

    LONGS_EQUAL(1, result);
    mock().checkExpectations();
}