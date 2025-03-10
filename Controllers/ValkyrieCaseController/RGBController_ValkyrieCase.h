/*---------------------------------------------------------*\
| RGBController_ValkyrieCase.cpp                            |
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
#include "ValkyrieCaseController.h"

class RGBController_ValkyrieCase : public RGBController
{
public:
    RGBController_ValkyrieCase(ValkyrieCaseController* controller_ptr);
    ~RGBController_ValkyrieCase();

    void        SetupZones();
    void        ResizeZone(int zone, int new_size);
    
    void        DeviceUpdateLEDs();
    void        UpdateZoneLEDs(int zone);
    void        UpdateSingleLED(int led);
    
    void        DeviceUpdateMode();
    void        DeviceSaveMode();

private:
    ValkyrieCaseController* controller;
}; 