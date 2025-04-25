/*---------------------------------------------------------*\
| MachenikeG5ProController.h                                |
|                                                           |
|   Driver for Machenike G5 Pro Gaming Controller           |
|                                                           |
|   Soufian Batta                                  Feb 2025 |
|                                                           |
|   This file is part of the OpenRGB project                |
|   SPDX-License-Identifier: GPL-2.0-only                   |
\*---------------------------------------------------------*/

#pragma once

#include <string>
#include <hidapi.h>
#include "RGBController.h"

#define MACHENIKEG5PRO_USB_BUFFER_SIZE                 33

class MachenikeG5ProController
{
public:
    MachenikeG5ProController(hid_device* dev_handle, const char* path);
    ~MachenikeG5ProController();

    const char*     GetPath();
    std::string     GetSerialString();
    std::string     GetDeviceLocation();

    void            SendDirect(const mode * direct);

private:
    void            SetDevice(hid_device * device);
    void            SendStartCommand();
    void            SetColorCommand(RGBColor color);
    void            SetBrightness(unsigned int brightness);
    void            SendEndCommand();

    hid_device*     dev;
    std::string     location;
};


