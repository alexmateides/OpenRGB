/*---------------------------------------------------------*\
| HYTEKeyboardControllerDetect.cpp                          |
|                                                           |
|   Detector for HYTE keyboard                              |
|                                                           |
|   Adam Honse (calcprogrammer1@gmail.com)      30 Oct 2024 |
|                                                           |
|   This file is part of the OpenRGB project                |
|   SPDX-License-Identifier: GPL-2.0-only                   |
\*---------------------------------------------------------*/

#include "HidDetector.h"
#include "HYTEKeyboardController.h"
#include "RGBController_HYTEKeyboard.h"

/*---------------------------------------------------------*\
| HYTE vendor ID                                            |
\*---------------------------------------------------------*/
#define HYTE_VID                                    0x3402

/*---------------------------------------------------------*\
| HYTE keyboard product IDs                                 |
\*---------------------------------------------------------*/
#define HYTE_KEEB_TKL_PID                           0x0300

static Controllers DetectHYTEKeyboard(hid_device_info* info, const std::string& /*name*/)
{
    Controllers result;
    hid_device* dev = hid_open_path(info->path);

    if(dev)
    {
        HYTEKeyboardController*     controller     = new HYTEKeyboardController(dev, info->path);
        RGBController_HYTEKeyboard* rgb_controller = new RGBController_HYTEKeyboard(controller);
        result.push_back(rgb_controller);
    }
    return result;
}

REGISTER_HID_DETECTOR_PU("HYTE Keeb TKL", DetectHYTEKeyboard, HYTE_VID, HYTE_KEEB_TKL_PID, 0xFF11, 0xF0);
