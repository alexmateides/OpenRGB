/*---------------------------------------------------------*\
| RGBController_MSIMysticLight1565.cpp                          |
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

/**------------------------------------------------------------------*\
    @name MSI MS-1565 Mystic Light Keyboard (64 Byte)
    @category Keyboard
    @type USB
    @save :robot:
    @effects :white_check_mark:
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
    SetupModes();
    SetupColors();
}

void RGBController_MSIMysticLight1565::DeviceUpdateMode()
{
    DeviceUpdateLEDs();
}

void RGBController_MSIMysticLight1565::DeviceUpdateLEDs()
{
    mode &Mode = modes[active_mode];
    MSI_1565_MODE msi_mode = (MSI_1565_MODE)Mode.value;
    //MSI_SPEED speed = (MSI_SPEED)Mode.speed;
    //MSI_BRIGHTNESS brightness = (MSI_BRIGHTNESS)(Mode.brightness);
    //Color led_colors[MSI_64_MAX_COLORS] = {};
    /*unsigned int num_colors = 0;
    if(Mode.flags & MODE_FLAG_HAS_MODE_SPECIFIC_COLOR)
    {
        num_colors = (unsigned int)Mode.colors.size();
        for(unsigned int i = 0; i < num_colors; i++)
        {
            led_colors[i].R = RGBGetRValue(Mode.colors[i]);
            led_colors[i].G = RGBGetGValue(Mode.colors[i]);
            led_colors[i].B = RGBGetBValue(Mode.colors[i]);
        }
    }*/
    ColorKeyFrame ck[2];
    ck[0].time_frame = 0;
    ck[0].color.R = RGBGetRValue(Mode.colors[0]);
    ck[0].color.G = RGBGetGValue(Mode.colors[0]);
    ck[0].color.B = RGBGetBValue(Mode.colors[0]);

    ck[1].time_frame = 100;
    ck[1].color.R = RGBGetRValue(Mode.colors[0]);
    ck[1].color.G = RGBGetGValue(Mode.colors[0]);
    ck[1].color.B = RGBGetBValue(Mode.colors[0]);

    ColorKeyFrame color_keyframes[2] = {};

    color_keyframes[0] = ck[0];
    color_keyframes[1] = ck[1];

    controller->SetMode(msi_mode, 0, 0, color_keyframes);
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
    //unsigned int TRANSITION=MODE_FLAG_HAS_BRIGHTNESS | MODE_FLAG_HAS_SPEED | MODE_FLAG_HAS_MODE_SPECIFIC_COLOR;
    SetupMode("Off", MSI_1565_MODE::MSI_1565_OFF, 0);
    SetupMode("Static",MSI_1565_MODE::MSI_1565_STEADY, MODE_FLAG_HAS_MODE_SPECIFIC_COLOR /*| MODE_FLAG_HAS_MODE_SPECIFIC_COLOR*/);
    //SetupMode("Breathing",             MSI_1565_MODE::MSI_1565_BREATHING,      TRANSITION);
    //SetupMode("Spectrum Cycle",        MSI_1565_MODE::MSI_1565_CYCLE,          TRANSITION);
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
        Mode.colors.push_back(0);
    }
    /*if(flags & MODE_FLAG_HAS_BRIGHTNESS)
    {
        Mode.brightness_min = MSI_BRIGHTNESS_LEVEL_10;
        Mode.brightness_max = MSI_BRIGHTNESS_LEVEL_100;
        Mode.brightness     = MSI_BRIGHTNESS_LEVEL_100;
    }
    if(flags & MODE_FLAG_HAS_SPEED)
    {
        Mode.speed_min = MSI_SPEED_LOW;
        Mode.speed_max = MSI_SPEED_HIGH;
        Mode.speed     = MSI_SPEED_LOW;
    }*/
    if(flags & MODE_FLAG_HAS_MODE_SPECIFIC_COLOR)
    {
        Mode.color_mode= MSI_MODE_COLOR_RING_DOUBLE_FLASHING;
        Mode.colors_min = 1;
        Mode.colors_max = 1;
        /*if (flags & MODE_FLAG_HAS_SPEED)
        {
            Mode.colors_max = MSI_1565_MAX_COLORS;
        }*/
    /*-------------------------------------------------*\
    | Set up colors for rainbow cycle                   |
    \*-------------------------------------------------*/
        Mode.colors.push_back(0xFFFFFF);
        Mode.colors.push_back(0x000050FF);
        Mode.colors.push_back(0x0000FFFF);
        Mode.colors.push_back(0x0000FF00);
        Mode.colors.push_back(0x00FF0000);
        Mode.colors.push_back(0x00FF0096);
        Mode.colors.push_back(0x00FF00FF);
    }
    modes.push_back(Mode);
}
