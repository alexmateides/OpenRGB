/*---------------------------------------------------------*\
| AirgooControllerDetect.cpp                                |
|                                                           |
|   Detector for Airgoo Devices                             |
|                                                           |
|   Airgoo                                     19 Jun 2025  |
|                                                           |
|   This file is part of the OpenRGB project                |
|   SPDX-License-Identifier: GPL-2.0-only                   |
\*---------------------------------------------------------*/


#include <hidapi.h>
#include "Detector.h"
#include "AirgooController.h"
#include "RGBController_Airgoo.h"

void DetectAirgooControllers(hid_device_info* info, const std::string& name)
{
    hid_device* dev = hid_open_path(info->path);
    if(dev)
    {
        wchar_t product[128];
        hid_get_product_string(dev, product, 128);
        std::wstring product_str(product);
        AirgooController*     controller            = new AirgooController(dev, info->path,info->product_id);
        RGBController_Airgoo* rgb_controller        = new RGBController_Airgoo(controller);
        rgb_controller->name                        = name;
        ResourceManager::get()->RegisterRGBController(rgb_controller);
    }
}

REGISTER_HID_DETECTOR("Airgoo AG-DRGB04", DetectAirgooControllers, AIRGOODRGB_VID, AG_DRGB_04_PID);
REGISTER_HID_DETECTOR("Airgoo AG-DRGB16", DetectAirgooControllers, AIRGOODRGB_VID, AG_DRGB_16_PID);
