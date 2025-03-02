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

#pragma once

#include <string>
#include <vector>
#include "RGBController.h"
#include "hidapi.h"

/*-----------------------------------------------------*\
| ValkyrieCrate vendor ID                               |
\*-----------------------------------------------------*/
#define VALKYRIE_CRATE_VID                  0x374A

/*-----------------------------------------------------*\
| Product IDs                                           |
\*-----------------------------------------------------*/
#define VALKYRIE_CRATE_PID                  0xA012

class ValkyrieCrateController
{
private:
    hid_device*             dev;
    std::string             location;
    unsigned short          usb_pid;
    int                     interface_num;
    
    // 添加需要的成员变量
    unsigned char           current_mode;
    unsigned char           current_speed;
    unsigned char           current_direction;
    unsigned char           current_brightness;

public:
    ValkyrieCrateController(hid_device* dev_handle, const char* path, const unsigned short pid, const int interface);
    ~ValkyrieCrateController();

    std::string     GetDeviceLocation();
    std::string     GetSerialString();
    unsigned short  GetUSBPID();
    int             GetInterfaceNum();
    
    // 添加需要的方法
    void            SetLEDs(unsigned char* colors);
    void            SetMode(unsigned char mode, unsigned char speed);
    void            SetMode(unsigned char mode, unsigned char speed, unsigned char direction, unsigned char brightness);
    void            SetModeColor(unsigned char red, unsigned char green, unsigned char blue);
    void            SetBrightness(unsigned char brightness_value);
    void            SetDirection(unsigned char direction_value);
    void            SaveSettings();
}; 