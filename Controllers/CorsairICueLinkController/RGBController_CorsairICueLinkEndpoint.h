/*---------------------------------------------------------*\
| RGBController_CorsairICueLinkEndpoint.h                   |
|                                                           |
|   Driver for Corsair iCue Link Endpoint Devices           |
|                                                           |
|   Aiden Vigue (acvigue)                       2 Mar 2025  |
|                                                           |
|   This file is part of the OpenRGB project                 |
|   SPDX-License-Identifier: GPL-2.0-only                    |
\*---------------------------------------------------------*/

#pragma once

#include <functional>

#include "RGBController.h"
#include "CorsairICueLinkProtocol.h"

class RGBController_CorsairICueLinkEndpoint : public RGBController
{
public:
    RGBController_CorsairICueLinkEndpoint(CorsairICueLinkDeviceType* device_type,
        std::vector<unsigned char> endpoint_id, std::string name, std::function<void(RGBController_CorsairICueLinkEndpoint*)> destroy_func, std::function<void()> update_func);
    ~RGBController_CorsairICueLinkEndpoint();

    void        SetupZones();

    void        ResizeZone(int zone, int new_size);
    void        DeviceUpdateLEDs();
    void        UpdateZoneLEDs(int zone);
    void        UpdateSingleLED(int led);

    void        DeviceUpdateMode();

private:
    CorsairICueLinkDeviceType   device_type;
    std::vector<unsigned char>  endpoint_id;
    std::function<void(RGBController_CorsairICueLinkEndpoint*)> destroy_func;
    std::function<void()> update_func;
};
