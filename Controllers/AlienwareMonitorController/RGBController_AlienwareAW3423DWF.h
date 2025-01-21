#pragma once

#include "RGBController.h"
#include "AlienwareAW3423DWFController.h"

class RGBController_AlienwareAW3423DWF : public RGBController
{
public:
    explicit RGBController_AlienwareAW3423DWF(AlienwareAW3423DWFController* controller_ptr);
    ~RGBController_AlienwareAW3423DWF() override;

    void        SetupZones();
    void        ResizeZone(int zone, int new_size) override;

    void        DeviceUpdateLEDs() override;
    void        UpdateZoneLEDs(int zone) override;
    void        UpdateSingleLED(int led) override;

    void        DeviceUpdateMode() override;

private:
    AlienwareAW3423DWFController* controller;
};
