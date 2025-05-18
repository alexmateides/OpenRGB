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
    { "H6117", 50  },
    { "H6110", 1  },
    { "H6163", 50  },
    { "H6159", 1  },
    { "H6182", 1  },
    { "H6141", 1  },
    { "H6143", 50  },
    { "H6144", 50  },
    { "H6052", 1  },
    { "H6072", 66  },
    { "H615A", 1  },
    { "H6062", 57  },
    { "H615B", 1  },
    { "H615C", 1  },
    { "H615D", 1  },
    { "H7012", 1  },
    { "H7013", 1  },
    { "H7021", 15  },
    { "H6051", 1  },
    { "H7050", 15  },
    { "H6056", 1  },
    { "H6061", 1  },
    { "H6073", 1  },
    { "H618A", 15  },
    { "H618C", 30  },
    { "H619A", 20  },
    { "H619C", 40  },
    { "H6076", 14  },
    { "H619E", 40  },
    { "H618E", 30  },
    { "H61A0", 42  },
    { "H7060", 4  },
    { "H610A", 24  },
    { "H6172", 40  },
    { "H619Z", 12  },
    { "H6087", 4  },
    { "H619B", 30  },
    { "H619D", 30  },
    { "H6059", 1  },
    { "H7028", 15  },
    { "H61A1", 28  },
    { "H61A2", 70  },
    { "H61B2", 30  },
    { "H6066", 6  },
    { "H6067", 6  },
    { "H6173", 40  },
    { "H7041", 25  },
    { "H7042", 50  },
    { "H7061", 2  },
    { "H615E", 1  },
    { "H7051", 25  },
    { "H7062", 6  },
    { "H6046", 10  },
    { "H618F", 45  },
    { "H610B", 112  },
    { "H61A3", 56  },
    { "H6047", 20  },
    { "H61E1", 50  },
    { "H7065", 2  },
    { "H6065", 12  },
    { "H6078", 1  },
    { "H705A", 36  },
    { "H61A5", 140  },
    { "H705B", 36  },
    { "H6168", 38  },
    { "H7055", 8  },
    { "H70B1", 520  },
    { "H61A8", 140  },
    { "H61E0", 20  },
    { "H61C3", 42  },
    { "H61C2", 28  },
    { "H705C", 36  },
    { "H7033", 45  },
    { "H6088", 6  },
    { "H61B1", 50  },
    { "H7066", 4  },
    { "H61C5", 70  },
    { "H61BE", 40  },
    { "H61BC", 40  },
    { "H61BA", 20  },
    { "H606A", 33  },
    { "H70C1", 100  },
    { "H70C2", 200  },
    { "H706A", 120  },
    { "H706B", 120  },
    { "H608A", 25  },
    { "H706C", 120  },
    { "H6175", 20  },
    { "H6176", 60  },
    { "H60A0", 13  },
    { "H6167", 12  },
    { "H608B", 15  },
    { "H608C", 10  },
    { "H61A9", 180  },
    { "H70BC", 400  },
    { "H6042", 15  },
    { "H6043", 30  },
    { "H608D", 50  },
    { "H6020", 150  },
    { "H7075", 10  },
    { "H616C", 40  },
    { "H616D", 30  },
    { "H616E", 40  },
    { "H7052", 15  },
    { "H7053", 30  },
    { "H607C", 144  },
    { "H6063", 66  },
    { "H7063", 3  },
    { "H705D", 108  },
    { "H705E", 108  },
    { "H705F", 108  },
    { "H805A", 108  },
    { "H805B", 108  },
    { "H805C", 108  },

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
