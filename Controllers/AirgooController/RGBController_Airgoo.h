/*---------------------------------------------------------*\
| RGBController_Airgoo.h                                    |
|                                                           |
|   Driver for Airgoo Controller                            |
|                                                           |
|   Airgoo                                     19 Jun 2025  |
|                                                           |
|   This file is part of the OpenRGB project                |
|   SPDX-License-Identifier: GPL-2.0-only                   |
\*---------------------------------------------------------*/


#pragma once

#include "RGBController.h"
#include "AirgooController.h"

class RGBController_Airgoo : public RGBController
{
public:
    RGBController_Airgoo(AirgooController* controller_ptr);
    ~RGBController_Airgoo();

    void        SetupZones();
    void        ResizeZone(int zone, int new_size);
    void        DeviceUpdateLEDs();
    void        UpdateZoneLEDs(int zone);
    void        UpdateSingleLED(int led);
    void        DeviceUpdateMode();

private:
    AirgooController*     controller;
    std::vector<unsigned int>   leds_channel;
    std::vector<unsigned int>   zones_channel;
    unsigned int Version   = 4;
};
