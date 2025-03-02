/*---------------------------------------------------------*\
| RGBController_ValkyrieCrate.cpp                           |
|                                                           |
|   Driver for Valkyrie keyboard                            |
|                                                           |
|   Nollie (Nuonuo)                             06 Dec 2023 |
|   Bartholomew Ho (imnotmental)                01 Feb 2024 |
|                                                           |
|   This file is part of the OpenRGB project                |
|   SPDX-License-Identifier: GPL-2.0-only                   |
\*---------------------------------------------------------*/

#include <cstring>
#include "StringUtils.h"
#include "ValkyrieCrateController.h"
#include "RGBController_ValkyrieCrate.h"
#include "LogManager.h"
#include "ResourceManager.h"

RGBController_ValkyrieCrate::RGBController_ValkyrieCrate(ValkyrieCrateController* controller_ptr)
{
    controller  = controller_ptr;

    name        = "Valkyrie Case Ambient Light";
    vendor      = "Valkyrie";
    type        = DEVICE_TYPE_LEDSTRIP;
    description = "Valkyrie Case Ambient Light Device";
    location    = controller->GetDeviceLocation();
    serial      = controller->GetSerialString();

    mode Static;
    Static.name       = "Static";
    Static.value      = 0;
    Static.flags      = MODE_FLAG_HAS_MODE_SPECIFIC_COLOR | MODE_FLAG_HAS_BRIGHTNESS | MODE_FLAG_MANUAL_SAVE;
    Static.color_mode = MODE_COLORS_PER_LED;
    Static.colors_min = 1;
    Static.colors_max = 1;
    Static.colors.resize(1);
    Static.brightness_min = 0;
    Static.brightness_max = 255;
    Static.brightness = 255;
    modes.push_back(Static);

    mode Breathing;
    Breathing.name       = "Single Color Breathing";
    Breathing.value      = 1;
    Breathing.flags      = MODE_FLAG_HAS_MODE_SPECIFIC_COLOR | MODE_FLAG_HAS_SPEED | MODE_FLAG_HAS_BRIGHTNESS | MODE_FLAG_MANUAL_SAVE;
    Breathing.speed_min  = 0;
    Breathing.speed_max  = 255;
    Breathing.brightness_min = 0;
    Breathing.brightness_max = 255;
    Breathing.brightness = 255;
    Breathing.colors_min = 1;
    Breathing.colors_max = 1;
    Breathing.speed      = 128;
    Breathing.color_mode = MODE_COLORS_PER_LED;
    Breathing.colors.resize(1);
    modes.push_back(Breathing);

    mode ColorBreathing;
    ColorBreathing.name       = "Spectrum Breathing";
    ColorBreathing.value      = 2;
    ColorBreathing.flags      = MODE_FLAG_HAS_SPEED | MODE_FLAG_HAS_BRIGHTNESS | MODE_FLAG_MANUAL_SAVE;
    ColorBreathing.speed_min  = 0;
    ColorBreathing.speed_max  = 255;
    ColorBreathing.brightness_min = 0;
    ColorBreathing.brightness_max = 255;
    ColorBreathing.brightness = 255;
    ColorBreathing.speed      = 128;
    ColorBreathing.color_mode = MODE_COLORS_NONE;
    modes.push_back(ColorBreathing);

    mode Neon;
    Neon.name       = "Neon";
    Neon.value      = 3;
    Neon.flags      = MODE_FLAG_HAS_SPEED | MODE_FLAG_HAS_DIRECTION_LR | MODE_FLAG_HAS_BRIGHTNESS | MODE_FLAG_MANUAL_SAVE;
    Neon.speed_min  = 0;
    Neon.speed_max  = 255;
    Neon.brightness_min = 0;
    Neon.brightness_max = 255;
    Neon.brightness = 255;
    Neon.speed      = 128;
    Neon.color_mode = MODE_COLORS_NONE;
    modes.push_back(Neon);

    mode Marquee;
    Marquee.name       = "Marquee";
    Marquee.value      = 4;
    Marquee.flags      = MODE_FLAG_HAS_MODE_SPECIFIC_COLOR | MODE_FLAG_HAS_SPEED | MODE_FLAG_HAS_DIRECTION_LR | MODE_FLAG_HAS_BRIGHTNESS | MODE_FLAG_MANUAL_SAVE;
    Marquee.speed_min  = 0;
    Marquee.speed_max  = 255;
    Marquee.brightness_min = 0;
    Marquee.brightness_max = 255;
    Marquee.brightness = 255;
    Marquee.colors_min = 1;
    Marquee.colors_max = 1;
    Marquee.speed      = 128;
    Marquee.color_mode = MODE_COLORS_PER_LED;
    Marquee.colors.resize(1);
    modes.push_back(Marquee);
    
    SetupZones();
}

RGBController_ValkyrieCrate::~RGBController_ValkyrieCrate()
{
    delete controller;
}

void RGBController_ValkyrieCrate::SetupZones()
{
    zone my_zone;
    my_zone.name          = "RGB Strip";
    my_zone.type          = ZONE_TYPE_LINEAR;
    my_zone.leds_min      = 60;
    my_zone.leds_max      = 60;
    my_zone.leds_count    = 60;
    my_zone.matrix_map    = NULL;
    zones.push_back(my_zone);

    for(unsigned int i = 0; i < my_zone.leds_count; i++)
    {
        led my_led;
        my_led.name = "LED " + std::to_string(i + 1);
        leds.push_back(my_led);
    }

    SetupColors();
}

void RGBController_ValkyrieCrate::ResizeZone(int /*zone*/, int /*new_size*/)
{
    /*---------------------------------------------------------*\
    | This device does not support resizing zones               |
    \*---------------------------------------------------------*/
}

void RGBController_ValkyrieCrate::DeviceUpdateLEDs()
{
    unsigned char colors[60 * 3];
    for(std::size_t led_idx = 0; led_idx < leds.size(); led_idx++)
    {
        colors[(led_idx * 3) + 0] = RGBGetRValue(leds[led_idx].value);
        colors[(led_idx * 3) + 1] = RGBGetGValue(leds[led_idx].value);
        colors[(led_idx * 3) + 2] = RGBGetBValue(leds[led_idx].value);
    }
    
    controller->SetLEDs(colors);
}

void RGBController_ValkyrieCrate::UpdateZoneLEDs(int /*zone*/)
{
    DeviceUpdateLEDs();
}

void RGBController_ValkyrieCrate::UpdateSingleLED(int /*led*/)
{
    DeviceUpdateLEDs();
}

void RGBController_ValkyrieCrate::DeviceUpdateMode()
{
    unsigned char mode_value = modes[active_mode].value;
    unsigned char mode_speed = modes[active_mode].speed;
    unsigned char brightness = modes[active_mode].brightness;
    
    LOG_DEBUG("[YKRGB] DeviceUpdateMode called - Mode: %02X, Speed: %02X, Brightness: %02X", 
              mode_value, mode_speed, brightness);
    
    controller->SetMode(mode_value, mode_speed);
    controller->SetBrightness(brightness);
    
    if(modes[active_mode].flags & MODE_FLAG_HAS_DIRECTION_LR)
    {
        LOG_DEBUG("[YKRGB] Setting direction: %02X", modes[active_mode].direction);
        controller->SetDirection(modes[active_mode].direction);
    }
    
    if(modes[active_mode].color_mode == MODE_COLORS_MODE_SPECIFIC)
    {
        LOG_DEBUG("[YKRGB] Setting color: R:%02X G:%02X B:%02X",
                  RGBGetRValue(modes[active_mode].colors[0]),
                  RGBGetGValue(modes[active_mode].colors[0]),
                  RGBGetBValue(modes[active_mode].colors[0]));
                  
        controller->SetModeColor(
            RGBGetRValue(modes[active_mode].colors[0]),
            RGBGetGValue(modes[active_mode].colors[0]),
            RGBGetBValue(modes[active_mode].colors[0])
        );
    }
}

void RGBController_ValkyrieCrate::UpdateMode()
{
    DeviceUpdateMode();
}

void RGBController_ValkyrieCrate::UpdateLEDs()
{
    DeviceUpdateLEDs();
}

void RGBController_ValkyrieCrate::DeviceUpdateBrightness()
{
    LOG_DEBUG("[YKRGB] DeviceUpdateBrightness called - Brightness: %02X", modes[active_mode].brightness);
    controller->SetBrightness(modes[active_mode].brightness);
}

void RGBController_ValkyrieCrate::DeviceUpdateDirection()
{
    LOG_DEBUG("[YKRGB] DeviceUpdateDirection called - Direction: %02X", modes[active_mode].direction);
    controller->SetDirection(modes[active_mode].direction);
}

void RGBController_ValkyrieCrate::DeviceSaveMode()
{
    LOG_DEBUG("[YKRGB] DeviceSaveMode called - Saving current settings");
    controller->SaveSettings();
} 
