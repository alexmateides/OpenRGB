/*---------------------------------------------------------*\
| RGBController_MQTT.h                                      |
|                                                           |
|   RGBController for MQTT devices                          |
|                                                           |
|   This file is part of the OpenRGB project                |
|   SPDX-License-Identifier: GPL-2.0-only                   |
\*---------------------------------------------------------*/

#pragma once

#include <vector>
#include "RGBController.h"
#include "MQTTController.h"

class RGBController_MQTT : public RGBController
{
public:
    RGBController_MQTT(std::vector<MQTTDevice> device_list);
    ~RGBController_MQTT();

    void        SetupZones();
    void        ResizeZone(int zone, int new_size);
    void        DeviceUpdateLEDs();
    void        UpdateZoneLEDs(int zone);
    void        UpdateSingleLED(int led);
    void        DeviceUpdateMode();
    void        SetCustomMode();

private:
    std::vector<MQTTDevice>     devices;
    MQTTController*             controller;
};
