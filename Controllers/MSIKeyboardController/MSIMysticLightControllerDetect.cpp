/*---------------------------------------------------------*\
| MSIMysticLightControllerDetect.cpp                        |
|                                                           |
|   Detector for MSI Mystic Light motherboards              |
|                                                           |
|   This file is part of the OpenRGB project                |
|   SPDX-License-Identifier: GPL-2.0-only                   |
\*---------------------------------------------------------*/

#include "Detector.h"
#include "MSIMysticLightKBController.h"
#include "RGBController_MSIMysticLightKB.h"
#include "dmiinfo.h"
#include "LogManager.h"

#define MSI_USB_VID         0x1462

/*----------------------------------------------------------------------------------------*\
|                                                                                          |
|   DetectMSIMysticLight1565Controller                                                     |
|                                                                                          |
|       Detect MSI Mystic Light KATANA keyboard                                            |
|                                                                                          |
\*----------------------------------------------------------------------------------------*/

void DetectMSIMysticLight1565Controller
    (
    hid_device_info*    info,
    const std::string&  /*name*/
    )
{
    hid_device* dev = hid_open_path(info->path);
    if(dev != nullptr)
    {
        MSIMysticLight1565Controller*     controller     = new MSIMysticLight1565Controller(dev, info->path);
        RGBController_MSIMysticLight1565* rgb_controller = new RGBController_MSIMysticLight1565(controller);
        ResourceManager::get()->RegisterRGBController(rgb_controller);
    }
}

REGISTER_HID_DETECTOR_PU("MSI Mystic Light MS_1565", DetectMSIMysticLight1565Controller, MSI_USB_VID, 0x1601, 0x00FF, 0x01);
