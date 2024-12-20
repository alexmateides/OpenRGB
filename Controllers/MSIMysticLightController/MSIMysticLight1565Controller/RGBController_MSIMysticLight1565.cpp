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
    SetupZones();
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
    zone left_zone;
    left_zone.name       = "Left";
    left_zone.type       = ZONE_TYPE_SINGLE;
    left_zone.leds_min   = 1;
    left_zone.leds_max   = 1;
    left_zone.leds_count = 1;
    left_zone.matrix_map = NULL;
    zones.push_back(left_zone);

    zone mid_left_zone;
    mid_left_zone.name       = "Mid Left";
    mid_left_zone.type       = ZONE_TYPE_SINGLE;
    mid_left_zone.leds_min   = 1;
    mid_left_zone.leds_max   = 1;
    mid_left_zone.leds_count = 1;
    mid_left_zone.matrix_map = NULL;
    zones.push_back(mid_left_zone);

    zone mid_right_zone;
    mid_right_zone.name       = "Mid Right";
    mid_right_zone.type       = ZONE_TYPE_SINGLE;
    mid_right_zone.leds_min   = 1;
    mid_right_zone.leds_max   = 1;
    mid_right_zone.leds_count = 1;
    mid_right_zone.matrix_map = NULL;
    zones.push_back(mid_right_zone);

    zone right_zone;
    right_zone.name       = "Right";
    right_zone.type       = ZONE_TYPE_SINGLE;
    right_zone.leds_min   = 1;
    right_zone.leds_max   = 1;
    right_zone.leds_count = 1;
    right_zone.matrix_map = NULL;
    zones.push_back(right_zone);

    led msi_led;
    msi_led.name = "MSI LED";
    leds.push_back(msi_led);
    leds.push_back(msi_led);
    leds.push_back(msi_led);
    leds.push_back(msi_led);
}

void RGBController_MSIMysticLight1565::DeviceUpdateMode()
{
    DeviceUpdateLEDs();
}

void RGBController_MSIMysticLight1565::DeviceUpdateLEDs()
{
    mode &Mode = modes[active_mode];
    MSI_1565_MODE msi_mode = (MSI_1565_MODE)Mode.value;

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

    controller->SetMode(msi_mode, speed1, speed2, wave_direction, ck);
}

void RGBController_MSIMysticLight1565::UpdateZoneLEDs(int /*zone*/)
{
    DeviceUpdateLEDs();
}

void RGBController_MSIMysticLight1565::UpdateSingleLED(int /*led*/)
{
    DeviceUpdateLEDs();
}

void RGBController_MSIMysticLight1565::SetupModes()
{
    //unsigned int TRANSITION = MODE_FLAG_HAS_SPEED | MODE_FLAG_HAS_MODE_SPECIFIC_COLOR;
    SetupMode("Off",        MSI_1565_MODE::MSI_1565_OFF,0);
    SetupMode("Steady",     MSI_1565_MODE::MSI_1565_STEADY,   MODE_FLAG_HAS_MODE_SPECIFIC_COLOR);
    SetupMode("Breathing",  MSI_1565_MODE::MSI_1565_BREATHING,MODE_FLAG_HAS_MODE_SPECIFIC_COLOR |
                                                                                MODE_FLAG_HAS_SPEED);
    SetupMode("Color Cycle",MSI_1565_MODE::MSI_1565_CYCLE,    MODE_FLAG_HAS_MODE_SPECIFIC_COLOR |
                                                                                MODE_FLAG_HAS_SPEED);
    SetupMode("Wave",       MSI_1565_MODE::MSI_1565_WAVE,     MODE_FLAG_HAS_MODE_SPECIFIC_COLOR |
                                                                                MODE_FLAG_HAS_SPEED |
                                                                                MODE_FLAG_HAS_DIRECTION_LR);
}

void RGBController_MSIMysticLight1565::SetupMode
(
    const char *name,
    MSI_1565_MODE mod,
    unsigned int flags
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
}
