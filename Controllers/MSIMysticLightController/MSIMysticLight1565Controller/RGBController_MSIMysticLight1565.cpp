/*---------------------------------------------------------*\
| RGBController_MSIMysticLight1565.cpp                      |
|                                                           |
|   Driver for MSI Mystic Light MS-1565 keyboard leds       |
|                                                           |
|   This file is part of the OpenRGB project                |
|   SPDX-License-Identifier: GPL-2.0-only                   |
\*---------------------------------------------------------*/

#include "RGBController_MSIMysticLight1565.h"
#include "MSIMysticLight1565Controller.h"
#include "MSIMysticLightCommon.h"
#include "RGBController.h"

#include <cstddef>

/**------------------------------------------------------------------*\
    @name MSI MS-1565 Mystic Light Keyboard (64 Byte)
    @category Keyboard
    @type USB
    @detectors DetectMSIMysticLight1565Controller
    @comment
\*-------------------------------------------------------------------*/

RGBController_MSIMysticLight1565::RGBController_MSIMysticLight1565
(
    MSIMysticLight1565Controller *controller_ptr
)
{
    controller  = controller_ptr;
    name        = controller->GetDeviceName();
    vendor      = "MSI";
    type        = DEVICE_TYPE_KEYBOARD;
    description = "MSI Mystic Light MS-1565";
    version     = controller->GetFWVersion();
    location    = controller->GetDeviceLocation();
    serial      = controller->GetSerial();
    SetupModes();
    SetupColors();
}

RGBController_MSIMysticLight1565::~RGBController_MSIMysticLight1565()
{
    delete controller;
}

void RGBController_MSIMysticLight1565::ResizeZone
(
    int /*zone*/,
    int /*new_size*/
)
{
}

void RGBController_MSIMysticLight1565::SetupZones()
{
}

void RGBController_MSIMysticLight1565::DeviceUpdateMode()
{
    DeviceUpdateLEDs();
}

void RGBController_MSIMysticLight1565::DeviceUpdateLEDs()
{
    mode &Mode = modes[active_mode];
    MSI_1565_MODE msi_mode = (MSI_1565_MODE)Mode.value;
    MS_1565_ZONE zone = controller->mode_zones[active_mode];

    /*----------------------------------*\
    | speed is cycle duration in 1/100s  |
    | Mode.speed = 0 % => speed = 12.00s |
    | Mode.speed = 50 % => speed = 7.50s |
    | Mode.speed = 100 % => speed = 3.00 |
    \*--------------------------------- */

    unsigned int speed = 1200 - 9 * Mode.speed;
    unsigned char speed2 =  (unsigned char)(speed & 0xFF);
    unsigned char speed1 =  (unsigned char)((speed & 0xFF00) >> 8);

    MSI_1565_WAVE_DIRECTION wave_direction = (MSI_1565_WAVE_DIRECTION)(Mode.direction);

    const size_t colors_size = Mode.colors.size();

    ColorKeyFrame ck[MAX_MSI_1565_KEYFRAMES] = {};

    for (size_t idx = 0; idx < colors_size; idx++) {
        ck[idx].time_frame = idx * 100 / colors_size;
        ck[idx].color.R = RGBGetRValue(Mode.colors[idx]);
        ck[idx].color.G = RGBGetGValue(Mode.colors[idx]);
        ck[idx].color.B = RGBGetBValue(Mode.colors[idx]);
    }
    ck[colors_size].time_frame = 100;
    ck[colors_size].color.R = RGBGetRValue(Mode.colors[0]);
    ck[colors_size].color.G = RGBGetGValue(Mode.colors[0]);
    ck[colors_size].color.B = RGBGetBValue(Mode.colors[0]);

    controller->SetMode(msi_mode, speed1, speed2, wave_direction, zone, ck);
}

void RGBController_MSIMysticLight1565::UpdateZoneLEDs(int /*zone*/)
{
}

void RGBController_MSIMysticLight1565::UpdateSingleLED(int /*led*/)
{
}

void RGBController_MSIMysticLight1565::SetupModes()
{
    SetupZonesMode("Off", MSI_1565_MODE::MSI_1565_OFF, 0);

    SetupMode("Steady",     MSI_1565_MODE::MSI_1565_STEADY,   MODE_FLAG_HAS_MODE_SPECIFIC_COLOR, MS_1565_ZONE_DEVICE);
    SetupMode("Steady zone 1",MSI_1565_MODE::MSI_1565_STEADY,   MODE_FLAG_HAS_MODE_SPECIFIC_COLOR, MS_1565_ZONE_1);
    SetupMode("Steady zone 2",MSI_1565_MODE::MSI_1565_STEADY,   MODE_FLAG_HAS_MODE_SPECIFIC_COLOR, MS_1565_ZONE_2);
    SetupMode("Steady zone 3",MSI_1565_MODE::MSI_1565_STEADY,   MODE_FLAG_HAS_MODE_SPECIFIC_COLOR, MS_1565_ZONE_3);
    SetupMode("Steady zone 4",MSI_1565_MODE::MSI_1565_STEADY,   MODE_FLAG_HAS_MODE_SPECIFIC_COLOR, MS_1565_ZONE_4);


    SetupMode("Breathing",  MSI_1565_MODE::MSI_1565_BREATHING,MODE_FLAG_HAS_MODE_SPECIFIC_COLOR |
                                                                                MODE_FLAG_HAS_SPEED, MS_1565_ZONE_DEVICE);
    for (int idx = 0; idx < 4; idx++)
    {
        SetupMode("Breathing zone " + std::to_string(idx + 1), MSI_1565_MODE::MSI_1565_BREATHING,
        MODE_FLAG_HAS_MODE_SPECIFIC_COLOR | MODE_FLAG_HAS_SPEED, MS_1565_ZONE(idx + 1));
    }

    SetupMode("Color Cycle",MSI_1565_MODE::MSI_1565_CYCLE,    MODE_FLAG_HAS_MODE_SPECIFIC_COLOR |
                                                                                MODE_FLAG_HAS_SPEED, MS_1565_ZONE_DEVICE);
    SetupMode("Wave",       MSI_1565_MODE::MSI_1565_WAVE,     MODE_FLAG_HAS_MODE_SPECIFIC_COLOR |
                                                                                MODE_FLAG_HAS_SPEED |
                                                                                MODE_FLAG_HAS_DIRECTION_LR, MS_1565_ZONE_DEVICE);
}

void RGBController_MSIMysticLight1565::SetupMode
(
    const std::string name,
    MSI_1565_MODE mod,
    unsigned int flags,
    MS_1565_ZONE zone
)
{
    mode Mode;
    Mode.name = name;
    Mode.value  = mod;
    Mode.flags  = flags;

    if (Mode.value == MSI_1565_MODE::MSI_1565_OFF)
    {
        Mode.color_mode= MODE_COLORS_NONE;
        Mode.colors_min = 0;
        Mode.colors_max = 0;
        Mode.colors.resize(1);
        modes.push_back(Mode);
        controller->mode_zones.push_back(zone);
        return;
    }

    if(flags & MODE_FLAG_HAS_MODE_SPECIFIC_COLOR)
    {
        Mode.color_mode= MODE_COLORS_MODE_SPECIFIC;
        Mode.colors_min = 1;
        if (Mode.value == MSI_1565_MODE::MSI_1565_STEADY)
        {
            Mode.colors_max = 1;
            Mode.colors.resize(1);
        }
        else
        {
            Mode.colors_max = MAX_MSI_1565_KEYFRAMES - 1;
            Mode.colors.resize(MAX_MSI_1565_KEYFRAMES - 1);
        }
    }

    if (flags & MODE_FLAG_HAS_SPEED)
    {
        Mode.speed_min = 0;
        Mode.speed_max = 100;
        Mode.speed     = 50;
    }

    if (flags & MODE_FLAG_HAS_DIRECTION_LR)
    {
        Mode.direction     = 0;
    }

    modes.push_back(Mode);
    controller->mode_zones.push_back(zone);
}

void RGBController_MSIMysticLight1565::SetupZonesMode
(
    const std::string name,
    MSI_1565_MODE mod,
    unsigned int flags
)
{
    SetupMode(name, mod, flags, MS_1565_ZONE_DEVICE);
    for (int idx = 0; idx < 4; idx++)
    {
        SetupMode(name + " zone " + std::to_string(idx + 1), mod, flags, MS_1565_ZONE(idx + 1));
    }
}
