/*---------------------------------------------------------*\
| RGBController_MountainKeyboard.h                          |
|                                                           |
|   RGBController for Mountain keyboard                     |
|                                                           |
|   Soufian Batta                                  Jan 2023 |
|                                                           |
|   This file is part of the OpenRGB project                |
|   SPDX-License-Identifier: GPL-2.0-only                   |
\*---------------------------------------------------------*/

#pragma once

#include <cstring>
#include "RGBController.h"
#include "Mountain60KeyboardController.h"

#define MOUNTAIN60_KEYBOARD_BRIGHTNESS_MIN           0
#define MOUNTAIN60_KEYBOARD_BRIGHTNESS_MAX         100

#define MOUNTAIN60_KEYBOARD_SPEED_MIN                0
#define MOUNTAIN60_KEYBOARD_SPEED_MAX                4
#define MOUNTAIN60_KEYBOARD_SPEED_DEFAULT            3
<<<<<<< HEAD
#define MOUNTAIN60_KEEP_LIVE_PERIOD           200ms
=======
>>>>>>> 6273a68394045beae7cd4566be57e5f640218ebf

enum
{
    MOUNTAIN60_KEYBOARD_MODE_DIRECT       = MOUNTAIN60_KEYBOARD_IDX_CUSTOM,
    MOUNTAIN60_KEYBOARD_MODE_STATIC       = MOUNTAIN60_KEYBOARD_IDX_STATIC,
    MOUNTAIN60_KEYBOARD_MODE_COLOR_WAVE   = MOUNTAIN60_KEYBOARD_IDX_COLOR_WAVE,
    MOUNTAIN60_KEYBOARD_MODE_TORNADO      = MOUNTAIN60_KEYBOARD_IDX_TORNADO,
    MOUNTAIN60_KEYBOARD_MODE_BREATHING    = MOUNTAIN60_KEYBOARD_IDX_BREATHING,
    MOUNTAIN60_KEYBOARD_MODE_REACTIVE     = MOUNTAIN60_KEYBOARD_IDX_REACTIVE,
    MOUNTAIN60_KEYBOARD_MODE_MATRIX       = MOUNTAIN60_KEYBOARD_IDX_MATRIX,
    MOUNTAIN60_KEYBOARD_MODE_YETI         = MOUNTAIN60_KEYBOARD_IDX_YETI,
    MOUNTAIN60_KEYBOARD_MODE_OFF          = MOUNTAIN60_KEYBOARD_IDX_OFF
};

class RGBController_Mountain60Keyboard : public RGBController
{
public:
    RGBController_Mountain60Keyboard(Mountain60KeyboardController* controller_ptr);
    ~RGBController_Mountain60Keyboard();

    void        SetupZones();

    void        ResizeZone(int zone, int new_size);

    void        DeviceUpdateLEDs();
    void        UpdateZoneLEDs(int zone);
    void        UpdateSingleLED(int led);

    void        DeviceUpdateMode();
    void        DeviceSaveMode();
<<<<<<< HEAD
    void        UpdateMountain();
=======
>>>>>>> 6273a68394045beae7cd4566be57e5f640218ebf

private:
    Mountain60KeyboardController* controller;
    unsigned char ConvertDirection(unsigned int direction, bool rotation);
    void          DeviceUpdate(const mode& current_mode);
<<<<<<< HEAD
    std::thread*                            mountain_thread;
    std::atomic<bool>                       mountaint_thread_running;
=======

>>>>>>> 6273a68394045beae7cd4566be57e5f640218ebf
};
