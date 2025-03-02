/*---------------------------------------------------------*\
| RGBController_ValkyrieCrate.cpp                           |
|                                                           |
|   Driver for Valkyrie case                                |
|                                                           |
|   KunKun                                      02 Mar 2025 |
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