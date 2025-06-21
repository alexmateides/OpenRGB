/*---------------------------------------------------------*\
| AirgooController_DRGB.h                                   |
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

#define AirgooController_VID              0x2486
#define AG_DRGB_04_PID         			  0x3204
#define AG_DRGB_16_PID                    0x3216

class RGBController_DRGB : public RGBController
{
public:
    RGBController_DRGB(DRGBController* controller_ptr);
    ~RGBController_DRGB();

    void        SetupZones();
    void        ResizeZone(int zone, int new_size);
    void        DeviceUpdateLEDs();
    void        UpdateZoneLEDs(int zone);
    void        UpdateSingleLED(int led);
    void        DeviceUpdateMode();

private:
    DRGBController*     controller;
    std::vector<unsigned int>   leds_channel;
    std::vector<unsigned int>   zones_channel;
    unsigned int Version   = 4;
};
