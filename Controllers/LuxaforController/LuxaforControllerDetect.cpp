/*---------------------------------------------------------*\
| LuxaforControllerDetect.cpp                               |
|                                                           |
|   Detector for Luxafor devices                            |
|                                                           |
|   Adam Honse (calcprogrammer1@gmail.com)      05 Sep 2024 |
|                                                           |
|   This file is part of the OpenRGB project                |
|   SPDX-License-Identifier: GPL-2.0-only                   |
\*---------------------------------------------------------*/

#include "HidDetector.h"
#include "LuxaforController.h"
#include "RGBController_Luxafor.h"

/*---------------------------------------------------------*\
| Luxafor USB Vendor ID                                     |
\*---------------------------------------------------------*/
#define LUXAFOR_VID                                 0x04D8

/*---------------------------------------------------------*\
| Luxafor USB Product ID                                    |
\*---------------------------------------------------------*/
#define LUXAFOR_FLAG_PID                            0xF372

GENERIC_HOTPLUGGABLE_DETECTOR(DetectLuxaforControllers, LuxaforController, RGBController_Luxafor)

REGISTER_HID_DETECTOR( "Luxafor Flag", DetectLuxaforControllers, LUXAFOR_VID, LUXAFOR_FLAG_PID );
