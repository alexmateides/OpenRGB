#pragma once
#include "RGBController.h"
#include "YKRGBController.h"

class RGBController_YKRGB : public RGBController
{
public:
    RGBController_YKRGB(YKRGBController* controller_ptr);
    ~RGBController_YKRGB();

    void        SetupZones();
    void        ResizeZone(int zone, int new_size);
    
    void        DeviceUpdateLEDs();
    void        UpdateZoneLEDs(int zone);
    void        UpdateSingleLED(int led);
    
    void        DeviceUpdateMode();
    // void        DeviceSaveMode();
    

    void        DeviceUpdateBrightness();
    void        DeviceUpdateDirection();

    void        UpdateMode();
    void        UpdateLEDs();

private:
    YKRGBController* controller;
}; 