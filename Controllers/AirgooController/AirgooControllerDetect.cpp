/*---------------------------------------------------------*\
| AirgooControllerDetect.cpp                                |
|                                                           |
|   Driver for Airgoo Controller                            |
|                                                           |
|   Airgoo                                     19 Jun 2025  |
|                                                           |
|   This file is part of the OpenRGB project                |
|   SPDX-License-Identifier: GPL-2.0-only                   |
\*---------------------------------------------------------*/


#include <hidapi.h>
#include "Detector.h"
#include "AirgooController.h"
#include "AirgooController_DRGB.h"

void DetectDRGBControllers(hid_device_info* info, const std::string& name)
{
    hid_device* dev = hid_open_path(info->path);
    if(dev)
    {
        wchar_t product[128];
        hid_get_product_string(dev, product, 128);
        std::wstring product_str(product);
        DRGBController*     controller              = new DRGBController(dev, info->path,info->product_id);
        RGBController_DRGB* rgb_controller          = new RGBController_DRGB(controller);
        rgb_controller->name                        = name;
        ResourceManager::get()->RegisterRGBController(rgb_controller);
    }
}

REGISTER_HID_DETECTOR("AG-DRGB04", DetectDRGBControllers, AirgooController_VID, AG_DRGB_04_PID);
REGISTER_HID_DETECTOR("AG-DRGB16", DetectDRGBControllers, AirgooController_VID, AG_DRGB_16_PID);
