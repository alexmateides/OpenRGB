/*---------------------------------------------------------*\
| RGBController_MachenikeG5Pro.cpp                          |
|                                                           |
|   Driver for Machenike G5 Pro Gaming Controller           |
|                                                           |
|   Soufian Batta                                  Feb 2025 |
|                                                           |
|   This file is part of the OpenRGB project                |
|   SPDX-License-Identifier: GPL-2.0-only                   |
\*---------------------------------------------------------*/


#include <RGBController.h>
#include "MachenikeG5ProController.h"

#define MACHENIKEG5PRO_BRIGHTNESS_MIN           0
#define MACHENIKEG5PRO_BRIGHTNESS_MAX         100

#define MACHENIKEG5PRO_DIRECT_MODE              0

class RGBController_MachenikeG5Pro : public RGBController
{
public:
    RGBController_MachenikeG5Pro(MachenikeG5ProController* controller_ptr);
    ~RGBController_MachenikeG5Pro();

    void        SetupZones();

    void        ResizeZone(int zone, int new_size);

    void        DeviceUpdateLEDs();
    void        UpdateZoneLEDs(int zone);
    void        UpdateSingleLED(int led);

    void        DeviceUpdateMode();
    void        DeviceSaveMode();
    void        UpdateMountain();

private:
    MachenikeG5ProController*               controller;
    std::atomic<bool>                       update_device;
    std::atomic<bool>                       found_device;
};
