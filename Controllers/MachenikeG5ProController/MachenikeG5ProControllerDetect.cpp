/*---------------------------------------------------------*\
|   MachenikeG5Pro_ControllerDetect.cpp                     |
|                                                           |
|   Detector for Machenike Controller                       |
|                                                           |
|   Soufian Batta                                  Feb 2025 |
|                                                           |
|   This file is part of the OpenRGB project                |
|   SPDX-License-Identifier: GPL-2.0-only                   |
\*---------------------------------------------------------*/

#include <hidapi.h>
#include "Detector.h"
#include "QMessageLogger"
#include "MachenikeG5ProController.h"
#include "RGBController_MachenikeG5Pro.h"

/*---------------------------------------------------------------*\
| Machenike vendor ID                                             |
\*---------------------------------------------------------------*/
#define MACHENIKE_VID                                        0x2345

/*----------------------------------------------------------------*\
| Machenike G5 Pro RGB Connection ID                               |
\*----------------------------------------------------------------*/
#define MACHENIKEG5PRO_PID                                   0xE02F
#define MACHENIKEG5PRO_INTERFACE                                 3
#define MACHENIKEG5PRO_U                                       0x01
#define MACHENIKEG5PRO_UP                                    0xffa0
/*----------------------------------------------------------------------------------------*\
|                                                                                          |
|   DetectMachenikeGamepadController                                                       |
|                                                                                          |
|       Tests the USB address to see if a Machenike RGB Gamepad controller exists there.   |
|                                                                                          |
\*----------------------------------------------------------------------------------------*/

void DetectMachenikeG5ProGamepadController(hid_device_info* info, const std::string& name)
{
    QMessageLogger* log = new QMessageLogger();

    log->info("Hello World");
    hid_device* dev = hid_open_path(info->path);
    if(dev)
    {
        MachenikeG5ProController*     controller     = new MachenikeG5ProController(dev, info->path);
        RGBController_MachenikeG5Pro* rgb_controller = new RGBController_MachenikeG5Pro(controller);
        rgb_controller->name = name;
        ResourceManager::get()->RegisterRGBController(rgb_controller);
    }
}
REGISTER_HID_DETECTOR("Machenike G5 Pro RGB Controller", DetectMachenikeG5ProGamepadController, MACHENIKE_VID,MACHENIKEG5PRO_PID);
