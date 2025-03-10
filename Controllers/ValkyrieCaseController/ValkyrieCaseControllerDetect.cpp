/*---------------------------------------------------------*\
| RGBController_ValkyrieCase.cpp                            |
|                                                           |
|   Driver for Valkyrie case                                |
|                                                           |
|   KunKun                                      10 Mar 2025 |
|                                                           |
|   This file is part of the OpenRGB project                |
|   SPDX-License-Identifier: GPL-2.0-only                   |
\*---------------------------------------------------------*/

#include <hidapi.h>
#include "Detector.h"
#include "ValkyrieCaseController.h"
#include "RGBController_ValkyrieCase.h"
#include "LogManager.h"

/******************************************************************************************\
*                                                                                          *
*   DetectValkyrieCaseControllers                                                          *
*                                                                                          *
*       Tests the USB address to see if a Valkyrie RGB Controller exists there.            *
*                                                                                          *
\******************************************************************************************/

void DetectValkyrieCaseControllers(hid_device_info* info, const std::string& name)
{
    hid_device* dev = hid_open_path(info->path);

    if(dev)
    {
        ValkyrieCaseController*       controller        = new ValkyrieCaseController(dev, info->path, info->product_id, info->interface_number);
        RGBController_ValkyrieCase*   rgb_controller    = new RGBController_ValkyrieCase(controller);
        rgb_controller->name                            = name;
        ResourceManager::get()->RegisterRGBController(rgb_controller);
    }
}

REGISTER_HID_DETECTOR_IPU("Valkyrie G-Series RGB Device", DetectValkyrieCaseControllers, VALKYRIE_CASE_VID, VALKYRIE_CASE_PID, 0, 0xFF00, 1); 