/*---------------------------------------------------------*\
|| YKRGBController_YKRGB.cpp                                 |
||                                                           |
||   Driver for YK RGB LED Controller                        |
||                                                           |
||   ZYK                                        28 Feb 2025  |
||                                                           |
||   This file is part of the OpenRGB project                |
||   SPDX-License-Identifier: GPL-2.0-only                   |
\*---------------------------------------------------------*/


#include "RGBController_YKRGB.h"
#include "ResourceManager.h"
#include "LogManager.h"

RGBController_YKRGB::RGBController_YKRGB(YKRGBController* controller_ptr)
{
    controller = controller_ptr;

    name        = "YK Device";
    vendor      = "YK";
    type        = DEVICE_TYPE_KEYBOARD;
    description = "YK Device";
    location    = controller->GetDeviceLocation();

    mode Static;
    Static.name       = "静态常亮";
    Static.value      = 0;
    Static.flags      = MODE_FLAG_HAS_MODE_SPECIFIC_COLOR | MODE_FLAG_HAS_BRIGHTNESS;
    Static.color_mode = MODE_COLORS_PER_LED;
    Static.colors_min = 1;
    Static.colors_max = 1;
    Static.colors.resize(1);
    Static.brightness_min = 0;
    Static.brightness_max = 255;
    Static.brightness = 255;
    modes.push_back(Static);

    mode Breathing;
    Breathing.name       = "单色呼吸";
    Breathing.value      = 1;
    Breathing.flags      = MODE_FLAG_HAS_MODE_SPECIFIC_COLOR | MODE_FLAG_HAS_SPEED | MODE_FLAG_HAS_BRIGHTNESS;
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
    ColorBreathing.name       = "炫彩呼吸";
    ColorBreathing.value      = 2;
    ColorBreathing.flags      = MODE_FLAG_HAS_SPEED | MODE_FLAG_HAS_BRIGHTNESS;
    ColorBreathing.speed_min  = 0;
    ColorBreathing.speed_max  = 255;
    ColorBreathing.brightness_min = 0;
    ColorBreathing.brightness_max = 255;
    ColorBreathing.brightness = 255;
    ColorBreathing.speed      = 128;
    ColorBreathing.color_mode = MODE_COLORS_NONE;
    modes.push_back(ColorBreathing);

    mode Neon;
    Neon.name       = "霓虹";
    Neon.value      = 3;
    Neon.flags      = MODE_FLAG_HAS_SPEED | MODE_FLAG_HAS_DIRECTION_LR | MODE_FLAG_HAS_BRIGHTNESS;
    Neon.speed_min  = 0;
    Neon.speed_max  = 255;
    Neon.brightness_min = 0;
    Neon.brightness_max = 255;
    Neon.brightness = 255;
    Neon.speed      = 128;
    Neon.color_mode = MODE_COLORS_NONE;
    modes.push_back(Neon);

    mode Marquee;
    Marquee.name       = "跑马";
    Marquee.value      = 4;
    Marquee.flags      = MODE_FLAG_HAS_MODE_SPECIFIC_COLOR | MODE_FLAG_HAS_SPEED | MODE_FLAG_HAS_DIRECTION_LR | MODE_FLAG_HAS_BRIGHTNESS;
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

RGBController_YKRGB::~RGBController_YKRGB()
{
    delete controller;
}

void RGBController_YKRGB::SetupZones()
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

void RGBController_YKRGB::ResizeZone(int /*zone*/, int /*new_size*/)
{
    /*---------------------------------------------------------*\
    | This device does not support resizing zones               |
    \*---------------------------------------------------------*/
}

void RGBController_YKRGB::DeviceUpdateLEDs()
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

void RGBController_YKRGB::UpdateZoneLEDs(int /*zone*/)
{
    DeviceUpdateLEDs();
}

void RGBController_YKRGB::UpdateSingleLED(int /*led*/)
{
    DeviceUpdateLEDs();
}

void RGBController_YKRGB::DeviceUpdateMode()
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

void RGBController_YKRGB::UpdateMode()
{
    DeviceUpdateMode();
}

void RGBController_YKRGB::UpdateLEDs()
{
    DeviceUpdateLEDs();
}

void RGBController_YKRGB::DeviceUpdateBrightness()
{
    LOG_DEBUG("[YKRGB] DeviceUpdateBrightness called - Brightness: %02X", modes[active_mode].brightness);
    controller->SetBrightness(modes[active_mode].brightness);
}

void RGBController_YKRGB::DeviceUpdateDirection()
{
    LOG_DEBUG("[YKRGB] DeviceUpdateDirection called - Direction: %02X", modes[active_mode].direction);
    controller->SetDirection(modes[active_mode].direction);
}

void DetectYKRGBControllers()
{
    hid_device_info* info = hid_enumerate(0x347A, 0xB101);

    while(info)
    {
        hid_device* dev = hid_open_path(info->path);
        
        if(dev)
        {
            YKRGBController* controller = new YKRGBController(dev);
            RGBController_YKRGB* rgb_controller = new RGBController_YKRGB(controller);
            ResourceManager::get()->RegisterRGBController(rgb_controller);
        }
        
        info = info->next;
    }
} 
