/*---------------------------------------------------------*\
| CorsairCommanderCoreXTControllerDetect.cpp                |
|                                                           |
|   Detector for Corsair Commander Core XT                  |
|                                                           |
|   Nikola Jurkovic (jurkovic.nikola)           15 Aug 2025 |
|                                                           |
|   This file is part of the OpenRGB project                |
|   SPDX-License-Identifier: GPL-2.0-only                   |
\*---------------------------------------------------------*/

#include <hidapi.h>
#include "Detector.h"
#include "LogManager.h"
#include "CorsairCommanderCoreXTController.h"
#include "RGBController_CorsairCommanderCoreXT.h"

#define CORSAIR_VID                     0x1B1C
#define CORSAIR_COMMANDER_CORE_XT_PID   0x0C2A

void DetectCorsairCommanderCoreXTControllers(hid_device_info* info, const std::string& name)
{
    hid_device* dev = hid_open_path(info->path);

    if(dev)
    {
        CorsairCommanderCoreXTController*   controller          = new CorsairCommanderCoreXTController(dev, info->path, name, info->serial_number);
        RGBController_CorsairCommanderCoreXT*   rgb_controller  = new RGBController_CorsairCommanderCoreXT(controller);

        ResourceManager::get()->RegisterRGBController(rgb_controller);
    }
}

REGISTER_HID_DETECTOR_IPU("Corsair Commander Core XT", DetectCorsairCommanderCoreXTControllers, CORSAIR_VID, CORSAIR_COMMANDER_CORE_XT_PID, 0x00, 0xFF42, 0x01);
