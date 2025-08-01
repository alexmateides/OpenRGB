/*---------------------------------------------------------*\
| CorsairICueLinkHubDetect.cpp                              |
|                                                           |
|   Driver for Corsair iCue Link System Hub                 |
|                                                           |
|   Aiden Vigue (acvigue)                       2 Mar 2025  |
|                                                           |
|   This file is part of the OpenRGB project                 |
|   SPDX-License-Identifier: GPL-2.0-only                    |
\*---------------------------------------------------------*/

#include <hidapi.h>
#include "Detector.h"
#include "LogManager.h"
#include "CorsairICueLinkHub.h"

#define CORSAIR_VID                         0x1B1C
#define CORSAIR_ICUE_LINK_SYSTEM_HUB_PID    0x0C3F

void DetectCorsairICueLinkHub(hid_device_info* info, const std::string& name)
{
    hid_device* dev = hid_open_path(info->path);

    if (dev)
    {
        //Hub will register child devices when it's ready
        //Handles deconstructing itself when no more devices are registered

        new CorsairICueLinkHub(dev, info->path, info->product_id);
    }
}

REGISTER_HID_DETECTOR_IPU("Corsair iCUE Link System Hub", DetectCorsairICueLinkHub, CORSAIR_VID, CORSAIR_ICUE_LINK_SYSTEM_HUB_PID, 0x00, 0xFF42, 0x01);
