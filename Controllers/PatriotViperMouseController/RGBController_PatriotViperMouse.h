/*---------------------------------------------------------*\
| RGBController_PatriotViperMouse.h                         |
|                                                           |
|   RGBController for Patriot Viper Mouse                   |
|                                                           |
|   mi4code                                     07 Apr 2025 |
|                                                           |
|   This file is part of the OpenRGB project                |
|   SPDX-License-Identifier: GPL-2.0-only                   |
\*---------------------------------------------------------*/

#pragma once

#include <hidapi.h>
#include "RGBController.h"

class RGBController_PatriotViperMouse : public RGBController
{
public:
    RGBController_PatriotViperMouse(hid_device* dev_handle, const char* path);
    ~RGBController_PatriotViperMouse();

    void        SetupZones();

    void        ResizeZone(int zone, int new_size);

    void        DeviceUpdateLEDs();
    void        UpdateZoneLEDs(int zone);
    void        UpdateSingleLED(int led);

    void        DeviceUpdateMode();

private:
    hid_device*             _dev;
    std::string             _location;
};
