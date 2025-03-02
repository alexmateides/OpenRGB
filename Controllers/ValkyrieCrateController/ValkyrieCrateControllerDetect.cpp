/*---------------------------------------------------------*\
| ValkyrieCrateControllerDetect.cpp                         |
|                                                           |
|   Detector for ValkyrieCrate RGB device                   |
|                                                           |
|   Nollie (Nuonuo)                             06 Dec 2023 |
|   Bartholomew Ho (imnotmental)                01 Feb 2024 |
|                                                           |
|   This file is part of the OpenRGB project                |
|   SPDX-License-Identifier: GPL-2.0-only                   |
\*---------------------------------------------------------*/

#include <hidapi.h>
#include "Detector.h"
#include "ValkyrieCrateController.h"
#include "RGBController_ValkyrieCrate.h"
#include "LogManager.h"

/******************************************************************************************\
*                                                                                          *
*   DetectValkyrieCrateControllers                                                         *
*                                                                                          *
*       Tests the USB address to see if a Valkyrie RGB Controller exists there.            *
*                                                                                          *
\******************************************************************************************/

void DetectValkyrieCrateControllers(hid_device_info* info, const std::string& name)
{
    hid_device* dev = hid_open_path(info->path);

    if(dev)
    {
        ValkyrieCrateController*       controller        = new ValkyrieCrateController(dev, info->path, info->product_id, info->interface_number);
        RGBController_ValkyrieCrate*   rgb_controller    = new RGBController_ValkyrieCrate(controller);
        rgb_controller->name                             = name;
        ResourceManager::get()->RegisterRGBController(rgb_controller);
    }
}

REGISTER_HID_DETECTOR_IPU("Valkyrie G-Series RGB Device", DetectValkyrieCrateControllers, VALKYRIE_CRATE_VID, VALKYRIE_CRATE_PID, 0, 0xFF00, 1);

// 如果上面的方法不起作用，可以尝试不指定使用情况页面
// REGISTER_HID_DETECTOR_I("ValkyrieCrate RGB Device", DetectValkyrieCrateControllers, VALKYRIE_CRATE_VID, VALKYRIE_CRATE_PID, 0);

// 或者尝试最简单的检测方法
// REGISTER_HID_DETECTOR("ValkyrieCrate RGB Device", DetectValkyrieCrateControllers, VALKYRIE_CRATE_VID, VALKYRIE_CRATE_PID); 