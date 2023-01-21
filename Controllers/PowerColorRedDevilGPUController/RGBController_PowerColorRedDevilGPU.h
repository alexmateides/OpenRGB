/*-----------------------------------------*\
|  RGBController_PowerColorRedDevilGPU.h    |
|                                           |
|  Generic RGB Interface for PowerColor     |
|  Red Devil GPU RGB controllers            |
|                                           |
|  Jana Rettig (SapphicKitten) 14.01.2023   |
\*-----------------------------------------*/

#pragma once

#include "RGBController.h"
#include "PowerColorRedDevilGPUController.h"

class RGBController_RedDevilGPU : public RGBController
{
public:
    RGBController_RedDevilGPU(RedDevilGPUController* controller_ptr);
    ~RGBController_RedDevilGPU();

    void        SetupZones();

    void        ResizeZone(int zone, int new_size);

    void        DeviceUpdateLEDs();
    void        UpdateZoneLEDs(int zone);
    void        UpdateSingleLED(int led);

    void        DeviceUpdateMode();

private:
    RedDevilGPUController* controller;
};
