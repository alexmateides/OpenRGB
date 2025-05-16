/*---------------------------------------------------------*\
| RGBController_Govee.cpp                                   |
|                                                           |
|   RGBController for Govee wireless lighting devices       |
|                                                           |
|   Adam Honse (calcprogrammer1@gmail.com)      27 Dec 2023 |
|                                                           |
|   This file is part of the OpenRGB project                |
|   SPDX-License-Identifier: GPL-2.0-only                   |
\*---------------------------------------------------------*/

#include <map>
#include "RGBController_Govee.h"

using namespace std::chrono_literals;

static std::map<std::string, unsigned int> govee_led_counts
{
    { "H6117", 50, false  },
    { "H6110", 1, false  },
    { "H6163", 50, false  },
    { "H6159", 1, false  },
    { "H6182", 1, false  },
    { "H6141", 1, false  },
    { "H6143", 50, false  },
    { "H6144", 50, false  },
    { "H6052", 1, false  },
    { "H6072", 66, true  },
    { "H615A", 1, false  },
    { "H6062", 57, true  },
    { "H615B", 1, false  },
    { "H615C", 1, false  },
    { "H615D", 1, false  },
    { "H7012", 1, false  },
    { "H7013", 1, false  },
    { "H7021", 15, false  },
    { "H6051", 1, false  },
    { "H7050", 15, false  },
    { "H6056", 1, true  },
    { "H6061", 1, true  },
    { "H6073", 1, false  },
    { "H618A", 15, false  },
    { "H618C", 30, false  },
    { "H619A", 20, true  },
    { "H619C", 40, true  },
    { "H6076", 14, false  },
    { "H619E", 40, true  },
    { "H618E", 30, false  },
    { "H61A0", 42, true  },
    { "H7060", 4, false  },
    { "H610A", 24, false  },
    { "H6172", 40, false  },
    { "H619Z", 12, true  },
    { "H6087", 4, false  },
    { "H619B", 30, true  },
    { "H619D", 30, true  },
    { "H6059", 1, false  },
    { "H7028", 15, false  },
    { "H61A1", 28, true  },
    { "H61A2", 70, true  },
    { "H61B2", 30, false  },
    { "H6066", 6, true  },
    { "H6067", 6, true  },
    { "H6173", 40, false  },
    { "H7041", 25, false  },
    { "H7042", 50, false  },
    { "H7061", 2, false  },
    { "H615E", 1, false  },
    { "H7051", 25, false  },
    { "H7062", 6, false  },
    { "H6046", 10, false  },
    { "H618F", 45, false  },
    { "H610B", 112, false  },
    { "H61A3", 56, true  },
    { "H6047", 20, true  },
    { "H61E1", 50, true  },
    { "H7065", 2, false  },
    { "H6065", 12, true  },
    { "H6078", 1, false  },
    { "H705A", 36, false  },
    { "H61A5", 140, true  },
    { "H705B", 36, false  },
    { "H6168", 38, false  },
    { "H7055", 8, false  },
    { "H70B1", 520, true  },
    { "H61A8", 140, false  },
    { "H61E0", 20, true  },
    { "H61C3", 42, true  },
    { "H61C2", 28, true  },
    { "H705C", 36, false  },
    { "H7033", 45, false  },
    { "H6088", 6, true  },
    { "H61B1", 50, false  },
    { "H7066", 4, false  },
    { "H61C5", 70, true  },
    { "H61BE", 40, true  },
    { "H61BC", 40, true  },
    { "H61BA", 20, true  },
    { "H606A", 33, true  },
    { "H70C1", 100, false  },
    { "H70C2", 200, false  },
    { "H706A", 120, false  },
    { "H706B", 120, false  },
    { "H608A", 25, true  },
    { "H706C", 120, false  },
    { "H6175", 20, false  },
    { "H6176", 60, false  },
    { "H60A0", 13, false  },
    { "H6167", 12, false  },
    { "H608B", 15, true  },
    { "H608C", 10, true  },
    { "H61A9", 180, false  },
    { "H70BC", 400, true  },
    { "H6042", 15, true  },
    { "H6043", 30, true  },
    { "H608D", 50, true  },
    { "H6020", 150, true  },
    { "H7075", 10, false  },
    { "H616C", 40, false  },
    { "H616D", 30, false  },
    { "H616E", 40, false  },
    { "H7052", 15, false  },
    { "H7053", 30, false  },
    { "H607C", 144, true  },
    { "H6063", 66, true  },
    { "H7063", 3, false  },
    { "H705D", 108, false  },
    { "H705E", 108, false  },
    { "H705F", 108, false  },
    { "H805A", 108, false  },
    { "H805B", 108, false  },
    { "H805C", 108, false  },

};

RGBController_Govee::RGBController_Govee(GoveeController* controller_ptr)
{
    controller  = controller_ptr;

    name        = "Govee " + controller->GetSku();
    vendor      = "Govee";
    type        = DEVICE_TYPE_LIGHT;
    description = "Govee Device";
    location    = controller->GetLocation();
    version     = controller->GetVersion();

    mode Static;
    Static.name         = "Static";
    Static.value        = 1;
    Static.flags        = MODE_FLAG_HAS_MODE_SPECIFIC_COLOR;
    Static.color_mode   = MODE_COLORS_MODE_SPECIFIC;
    Static.colors_min   = 1;
    Static.colors_max   = 1;
    Static.colors.resize(1);
    modes.push_back(Static);

    mode Direct;
    Direct.name         = "Direct";
    Direct.value        = 0;
    Direct.flags        = MODE_FLAG_HAS_PER_LED_COLOR;
    Direct.color_mode   = MODE_COLORS_PER_LED;
    modes.push_back(Direct);

    SetupZones();

    keepalive_thread_run    = 1;
    keepalive_thread        = new std::thread(&RGBController_Govee::KeepaliveThread, this);
}

RGBController_Govee::~RGBController_Govee()
{
    keepalive_thread_run = 0;
    keepalive_thread->join();
    delete keepalive_thread;

    delete controller;
}

void RGBController_Govee::SetupZones()
{
    unsigned int led_count = govee_led_counts[controller->GetSku()];

    zone strip;
    strip.name          = "Govee Strip";
    strip.type          = ZONE_TYPE_LINEAR;
    strip.leds_count    = led_count;
    strip.leds_min      = led_count;
    strip.leds_max      = led_count;
    strip.matrix_map    = NULL;
    zones.push_back(strip);

    for(std::size_t led_idx = 0; led_idx < strip.leds_count; led_idx++)
    {
        led strip_led;
        strip_led.name      = "Govee LED";
        leds.push_back(strip_led);
    }

    SetupColors();
}

void RGBController_Govee::ResizeZone(int /*zone*/, int /*new_size*/)
{
    /*---------------------------------------------------------*\
    | This device does not support resizing zones               |
    \*---------------------------------------------------------*/
}

void RGBController_Govee::DeviceUpdateLEDs()
{
    last_update_time = std::chrono::steady_clock::now();

    if(modes[active_mode].color_mode == MODE_COLORS_PER_LED)
    {
        controller->SendRazerData(&colors[0], colors.size());
    }
}

void RGBController_Govee::UpdateZoneLEDs(int /*zone*/)
{
    DeviceUpdateLEDs();
}

void RGBController_Govee::UpdateSingleLED(int /*led*/)
{
    DeviceUpdateLEDs();
}

void RGBController_Govee::DeviceUpdateMode()
{
    if(modes[active_mode].color_mode == MODE_COLORS_MODE_SPECIFIC)
    {
        unsigned char red = RGBGetRValue(modes[active_mode].colors[0]);
        unsigned char grn = RGBGetGValue(modes[active_mode].colors[0]);
        unsigned char blu = RGBGetBValue(modes[active_mode].colors[0]);
        controller->SetColor(red, grn, blu, 255);
    }
    else
    {
        controller->SendRazerEnable();
        DeviceUpdateLEDs();
    }
}

void RGBController_Govee::KeepaliveThread()
{
    while(keepalive_thread_run.load())
    {
        if((std::chrono::steady_clock::now() - last_update_time) > std::chrono::seconds(30))
        {
            DeviceUpdateLEDs();
        }
        std::this_thread::sleep_for(10s);
    }
}
