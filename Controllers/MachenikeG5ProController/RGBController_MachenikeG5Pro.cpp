/*---------------------------------------------------------*\
| RGBController_MachenikeG5Pro.h                            |
|                                                           |
|   Driver for Machenike G5 Pro Gaming Controller           |
|                                                           |
|   Soufian Batta                                  Feb 2025 |
|                                                           |
|   This file is part of the OpenRGB project                |
|   SPDX-License-Identifier: GPL-2.0-only                   |
\*---------------------------------------------------------*/


#include "RGBController_MachenikeG5Pro.h"

RGBController_MachenikeG5Pro::RGBController_MachenikeG5Pro(MachenikeG5ProController* controller_ptr)
{
    controller                          = controller_ptr;
    name                                = "Machenike G5 Pro";
    vendor                              = "Machenike";
    type                                = DEVICE_TYPE_GAMEPAD;
    description                         = "Machenike G5 Pro RGB Gaming Controller";
    location                            = controller->GetDeviceLocation();
    serial                              = controller->GetSerialString();

    mode Direct;
    Direct.name                         = "Direct";
    Direct.value                        = MACHENIKEG5PRO_DIRECT_MODE;
    Direct.flags                        = MODE_FLAG_HAS_PER_LED_COLOR | MODE_FLAG_HAS_BRIGHTNESS;
    Direct.brightness_min               = MACHENIKEG5PRO_BRIGHTNESS_MIN;
    Direct.brightness                   = MACHENIKEG5PRO_BRIGHTNESS_MAX;
    Direct.brightness_max               = MACHENIKEG5PRO_BRIGHTNESS_MAX;
    Direct.color_mode                   = MODE_COLORS_PER_LED;
    modes.push_back(Direct);

    SetupZones();

    found_device                        = true;
}

RGBController_MachenikeG5Pro::~RGBController_MachenikeG5Pro()
{
    update_device                       = false;

    delete controller;
}

void RGBController_MachenikeG5Pro::SetupZones()
{
    zone new_zone;
    matrix_map_type * new_map       = new matrix_map_type;

    new_zone.name                   = "Mountain Everest 60";
    new_zone.type                   = ZONE_TYPE_SINGLE;
    new_zone.leds_min               = 1;
    new_zone.leds_max               = 1;
    new_zone.leds_count             = 1;
    new_zone.matrix_map             = nullptr;

    for(unsigned int led_idx = 0; led_idx < new_zone.leds_count; led_idx++)
    {
        led new_led;
        new_led.name                = "RGB Strip";
        new_led.value               = 0;
        leds.push_back(new_led);
    }

    zones.push_back(new_zone);
    SetupColors();
    DeviceUpdateMode();
    update_device                   = true;
}

void RGBController_MachenikeG5Pro::ResizeZone(int /*zone*/, int /*new_size*/)
{
    /*---------------------------------------------------------*\
    | This device does not support resizing zones               |
    \*---------------------------------------------------------*/
}

void RGBController_MachenikeG5Pro::DeviceUpdateLEDs()
{
    if (update_device.load())
    {
        controller->SendDirect(&modes[active_mode]);
    }
}

void RGBController_MachenikeG5Pro::UpdateZoneLEDs(int /*zone*/)
{
    DeviceUpdateLEDs();
}

void RGBController_MachenikeG5Pro::UpdateSingleLED(int /*led*/)
{
    DeviceUpdateLEDs();
}

void RGBController_MachenikeG5Pro::DeviceUpdateMode()
{
    /*---------------------------------------------------------*\
    | Nothing to do because DeviceUpdateLEDs will run instead   |
    \*---------------------------------------------------------*/
}

void RGBController_MachenikeG5Pro::DeviceSaveMode()
{
    /*---------------------------------------------------------*\
    | Device does not support manual save                       |
    \*---------------------------------------------------------*/
}
