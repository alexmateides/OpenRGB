/*---------------------------------------------------------*\
| RGBController_CorsairCommanderCoreXT.cpp                  |
|                                                           |
|   RGBController for Corsair Commander Core XT             |
|                                                           |
|   Nikola Jurkovic (jurkovic.nikola)           15 Aug 2025 |
|                                                           |
|   This file is part of the OpenRGB project                |
|   SPDX-License-Identifier: GPL-2.0-only                   |
\*---------------------------------------------------------*/

#include "RGBController_CorsairCommanderCoreXT.h"

using namespace std::chrono_literals;

/**------------------------------------------------------------------*\
    @name Corsair Commander Core XT Controller
    @category Hub
    @type USB
    @save :x:
    @direct :white_check_mark:
    @effects :x:
    @detectors DetectCorsairCommanderCoreXTControllers
    @comment
\*-------------------------------------------------------------------*/

RGBController_CorsairCommanderCoreXT::RGBController_CorsairCommanderCoreXT(CorsairCommanderCoreXTController* controller)
{
    this->controller        = controller;

    name                    = controller->GetNameString();
    vendor                  = "Corsair";
    description             = "Commander Core XT";
    version                 = controller->GetFirmwareString();
    location                = controller->GetLocationString();
    serial                  = controller->GetSerialString();
    type                    = DEVICE_TYPE_COOLER;

    mode Direct;
    Direct.name             = "Direct";
    Direct.value            = 0;
    Direct.flags            = MODE_FLAG_HAS_PER_LED_COLOR;
    Direct.color_mode       = MODE_COLORS_PER_LED;
    modes.push_back(Direct);

    SetupZones();

    keepalive_thread_run    = 1;
    keepalive_thread        = new std::thread(&RGBController_CorsairCommanderCoreXT::KeepaliveThread, this);
}

RGBController_CorsairCommanderCoreXT::~RGBController_CorsairCommanderCoreXT()
{
    keepalive_thread_run = 0;
    keepalive_thread->join();
    delete keepalive_thread;

    delete controller;
}

void RGBController_CorsairCommanderCoreXT::SetupZones()
{
    zones.clear();
    leds.clear();

    unsigned char external_ports = 0;
    for(std::size_t zone_idx = 0; zone_idx < controller->GetDevices().size(); zone_idx++)
    {
        zone new_zone;
        LedDevice device = controller->GetDevices()[zone_idx];
        if(device.hub_device)
        {
            external_ports++;
        }

        if(device.led_channels > 0)
        {
            new_zone.name       = device.display_name;
            new_zone.type       = ZONE_TYPE_LINEAR;
            new_zone.leds_min   = device.led_channels;
            new_zone.leds_max   = new_zone.leds_min;
            new_zone.leds_count = new_zone.leds_min;
        }
        else
        {
            new_zone.name       = "RGB Port " + std::to_string((zone_idx + 1) - external_ports);
            new_zone.type       = ZONE_TYPE_LINEAR;
            new_zone.leds_min   = 0;
            new_zone.leds_max   = 34;
            new_zone.leds_count = 0;
        }

        zones.push_back(new_zone);

        for(unsigned int led_idx = 0; led_idx < new_zone.leds_count; led_idx++)
        {
            led new_led;
            new_led.name = "LED " + std::to_string(led_idx + 1);

            leds.push_back(new_led);
        }
    }

    SetupColors();
}

void RGBController_CorsairCommanderCoreXT::ResizeZone(int zone, int new_size)
{
    if((size_t) zone >= zones.size())
    {
        return;
    }

    if(((unsigned int)new_size >= zones[zone].leds_min) && ((unsigned int)new_size <= zones[zone].leds_max))
    {
        zones[zone].leds_count = new_size;
        SetupColors();
    }
}

void RGBController_CorsairCommanderCoreXT::DeviceUpdateLEDs()
{
    /*-----------------------------------------------------*\
    | Last update time                                      |
    \*-----------------------------------------------------*/
    last_update_time    = std::chrono::steady_clock::now();

    controller->UpdateLights(&colors[0], colors.size());
}

void RGBController_CorsairCommanderCoreXT::UpdateZoneLEDs(int /*zone*/)
{
    DeviceUpdateLEDs();
}

void RGBController_CorsairCommanderCoreXT::UpdateSingleLED(int /*led*/)
{
    DeviceUpdateLEDs();
}

void RGBController_CorsairCommanderCoreXT::DeviceUpdateMode()
{
    DeviceUpdateLEDs();
}

void RGBController_CorsairCommanderCoreXT::KeepaliveThread()
{
    while(keepalive_thread_run.load())
    {
        /*-----------------------------------------------------*\
        | Keep alive only if colors are not being updated       |
        \*-----------------------------------------------------*/
        if((std::chrono::steady_clock::now() - last_update_time) > std::chrono::seconds(10))
        {
            controller->Keepalive();
        }
        std::this_thread::sleep_for(2s);
    }
}
