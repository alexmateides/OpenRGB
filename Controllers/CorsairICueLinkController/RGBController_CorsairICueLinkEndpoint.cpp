/*---------------------------------------------------------*\
| RGBController_CorsairICueLinkEndpoint.cpp                 |
|                                                           |
|   Driver for Corsair iCue Link Endpoint Devices           |
|                                                           |
|   Aiden Vigue (acvigue)                       2 Mar 2025  |
|                                                           |
|   This file is part of the OpenRGB project                 |
|   SPDX-License-Identifier: GPL-2.0-only                    |
\*---------------------------------------------------------*/

#include "RGBController_CorsairICueLinkEndpoint.h"
#include "CorsairICueLinkProtocol.h"

/**------------------------------------------------------------------*\
    @name Corsair iCUE Link Endpoint Device Controller
    @category Cooler
    @type USB
    @save :x:
    @direct :white_check_mark:
    @effects :x:
    @detectors DetectCorsairICueLinkController
    @comment
\*-------------------------------------------------------------------*/

RGBController_CorsairICueLinkEndpoint::RGBController_CorsairICueLinkEndpoint(CorsairICueLinkDeviceType* device_type, std::vector<unsigned char> endpoint_id, std::string name, std::function<void(RGBController_CorsairICueLinkEndpoint*)> destroy_func, std::function<void()> update_func)
{
    this->device_type = *device_type;
    this->endpoint_id = endpoint_id;
    this->name = name;
    this->destroy_func = destroy_func;
    this->update_func = update_func;

    vendor = "Corsair";
    description = "iCUE Link Device: " + device_type->display_name;
    version = "N/A";
    location = "iCUE Link";
    serial = std::string(endpoint_id.begin(), endpoint_id.end());
    type = DEVICE_TYPE_COOLER;

    SetupZones();

    mode Direct;
    Direct.name = "Direct";
    Direct.value = 0;
    Direct.flags = MODE_FLAG_HAS_PER_LED_COLOR;
    Direct.color_mode = MODE_COLORS_PER_LED;
    modes.push_back(Direct);
}

RGBController_CorsairICueLinkEndpoint::~RGBController_CorsairICueLinkEndpoint()
{
    destroy_func(this);
}

void RGBController_CorsairICueLinkEndpoint::SetupZones()
{
    zones.resize(1);

    zones[0].name = "Zone 0";
    zones[0].type = ZONE_TYPE_LINEAR;
    zones[0].leds_min = 0;
    zones[0].leds_max = device_type.led_channels;
    zones[0].leds_count = zones[0].leds_max;

    leds.clear();
    colors.clear();

    for (unsigned int led_idx = 0; led_idx < zones[0].leds_count; led_idx++)
    {
        led new_led;
        new_led.name = "LED " + std::to_string(led_idx + 1);

        leds.push_back(new_led);
    }

    SetupColors();
}

void RGBController_CorsairICueLinkEndpoint::ResizeZone(int zone, int new_size)
{
    /*--------------------------------------*\
    | Device does not support resizing zones |
    \*--------------------------------------*/
}

void RGBController_CorsairICueLinkEndpoint::DeviceUpdateLEDs()
{
    update_func();
}

void RGBController_CorsairICueLinkEndpoint::UpdateZoneLEDs(int zone)
{
    update_func();
}

void RGBController_CorsairICueLinkEndpoint::UpdateSingleLED(int led)
{
    update_func();
}

void RGBController_CorsairICueLinkEndpoint::DeviceUpdateMode()
{
    update_func();
}
