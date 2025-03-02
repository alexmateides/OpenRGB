/*---------------------------------------------------------*\
| RGBController_ValkyrieCrate.cpp                           |
|                                                           |
|   Driver for Valkyrie case                                |
|                                                           |
|   KunKun                                      02 Mar 2025 |
|                                                           |
|   This file is part of the OpenRGB project                |
|   SPDX-License-Identifier: GPL-2.0-only                   |
\*---------------------------------------------------------*/

#pragma once

#include "RGBController.h"
#include "ValkyrieCrateController.h"

class RGBController_ValkyrieCrate : public RGBController
{
public:
    RGBController_ValkyrieCrate(ValkyrieCrateController* controller_ptr);
    ~RGBController_ValkyrieCrate();

    void        SetupZones();
    void        ResizeZone(int zone, int new_size);
    
    void        DeviceUpdateLEDs();
    void        UpdateZoneLEDs(int zone);
    void        UpdateSingleLED(int led);
    
    void        DeviceUpdateMode();
    void        DeviceSaveMode();

    void        UpdateMode();
    void        UpdateLEDs();

private:
    ValkyrieCrateController* controller;
}; 