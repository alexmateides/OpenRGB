/*---------------------------------------------------------*\
| RGBController_AlienwareAW3423DWF.h                        |
|                                                           |
|   RGBController for the Alienware AW3423DWF monitor       |
|                                                           |
|   Ferréol DUBOIS COLI (Fefe_du_973)           23 Jan 2025 |
|                                                           |
|   This file is part of the OpenRGB project                |
|   SPDX-License-Identifier: GPL-2.0-only                   |
\*---------------------------------------------------------*/

#include "RGBController_AlienwareAW3423DWF.h"

RGBController_AlienwareAW3423DWF::RGBController_AlienwareAW3423DWF(AlienwareAW3423DWFController* controller_ptr) :
    controller(controller_ptr)
{
    name        = "Alienware AW3423DWF";
    vendor      = "Alienware";
    type        = DEVICE_TYPE_ACCESSORY;
    description = "Alienware QD-OLED Monitor";
    location    = controller->GetLocation();
    serial      = controller->GetSerialString();

    mode Direct;
    Direct.name       = "Direct";
    Direct.value      = 0;
    Direct.flags      = MODE_FLAG_HAS_PER_LED_COLOR;
    Direct.color_mode = MODE_COLORS_PER_LED;
    modes.push_back(Direct);

    SetupZones();
}

RGBController_AlienwareAW3423DWF::~RGBController_AlienwareAW3423DWF()
{
    delete controller;
}

void RGBController_AlienwareAW3423DWF::SetupZones()
{
    //std::vector<std::string> led_names = {"Alien", "Number", "Switch", "All"};
    std::vector<std::string> led_names = {"All"};

    for(const auto& name : led_names)
    {
        zone new_zone;
        new_zone.name          = name;
        new_zone.type          = ZONE_TYPE_SINGLE;
        new_zone.leds_min      = 1;
        new_zone.leds_max      = 1;
        new_zone.leds_count    = 1;
        new_zone.matrix_map    = NULL;
        zones.push_back(new_zone);

        led new_led;
        new_led.name           = name;
        leds.push_back(new_led);
    }

    SetupColors();
}

void RGBController_AlienwareAW3423DWF::DeviceUpdateLEDs()
{
    for(unsigned int led_idx = 0; led_idx < leds.size(); led_idx++)
    {
        UpdateSingleLED(led_idx);
    }
}

void RGBController_AlienwareAW3423DWF::UpdateZoneLEDs(int zone)
{
    UpdateSingleLED(zone);
}

void RGBController_AlienwareAW3423DWF::UpdateSingleLED(int led)
{
    //unsigned char led_id = 0x01;
    //switch(led)
    //{
    //case 0: led_id = 0x01; break;  // Alien
    //case 1: led_id = 0x02; break;  // Number
    //case 2: led_id = 0x08; break;  // Switch
    //case 3: led_id = 0x0b; break;  // All
    //}

    unsigned char led_id = 0x0b;

    RGBColor color = colors[led];
    controller->SendColor(led_id,
                          RGBGetRValue(color),
                          RGBGetGValue(color),
                          RGBGetBValue(color));
}

void RGBController_AlienwareAW3423DWF::ResizeZone(int, int) {}
void RGBController_AlienwareAW3423DWF::DeviceUpdateMode() {}
