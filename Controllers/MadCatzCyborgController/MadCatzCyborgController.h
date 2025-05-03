/*---------------------------------------------------------*\
| MadCatzCyborgController.h                                   |
|                                                           |
|   Driver for MadCatz Cyborg Gaming Light                  |
|                                                           |
|   This file is part of the OpenRGB project                |
|   SPDX-License-Identifier: GPL-2.0-only                   |
|                                                           |
|   Protocol information:                                   |
|   The device uses a simple HID feature report protocol    |
|   Each command begins with a command byte:                |
|   0xA1 - Enable device                                    |
|   0xA2 - Set light color (RGB)                            |
|   0xA4 - Set light position                               |
|   0xA5 - Set vertical position                            |
|   0xA6 - Set light intensity (brightness)                 |
|   0xA7 - Reset device                                     |
\*---------------------------------------------------------*/

#pragma once

#include <string>
#include <hidapi.h>

class MadCatzCyborgController
{
public:
    MadCatzCyborgController(hid_device* dev_handle, const char* path);
    ~MadCatzCyborgController();

    std::string     GetDeviceLocation();
    std::string     GetSerialString();

    void            Initialize();
    void            SetLEDColor(unsigned char red, unsigned char green, unsigned char blue);
    void            SetIntensity(unsigned char intensity);
    void            SetPosition(unsigned char position_byte1, unsigned char position_byte2);
    void            SetVerticalPosition(unsigned char v_pos);

private:
    hid_device*     dev;
    std::string     location;
    
    void            UsbIdleRequest();
    void            UsbResetRequest();
    void            UsbGetReport();
    
    // Protocol constants
    enum Commands
    {
        CMD_ENABLE    = 0xA1,
        CMD_COLOR     = 0xA2,
        CMD_POSITION  = 0xA4,
        CMD_V_POS     = 0xA5,
        CMD_INTENSITY = 0xA6,
        CMD_RESET     = 0xA7
    };
    
    // Position enums
    enum Position_Byte1
    {
        POSITION_CENTER_BYTE1 = 0x00,
        POSITION_N_BYTE1      = 0x01,
        POSITION_NE_BYTE1     = 0x02,
        POSITION_E_BYTE1      = 0x04,
        POSITION_SE_BYTE1     = 0x08,
        POSITION_S_BYTE1      = 0x10,
        POSITION_SW_BYTE1     = 0x20,
        POSITION_W_BYTE1      = 0x40,
        POSITION_NW_BYTE1     = 0x80
    };
    
    enum Position_Byte2
    {
        POSITION_CENTER_BYTE2 = 0x01,
        POSITION_OTHER_BYTE2  = 0x00
    };
    
    // Vertical position enums
    enum VerticalPosition
    {
        VERTICAL_ANY    = 0x00,
        VERTICAL_LOW    = 0x08,
        VERTICAL_MIDDLE = 0x04,
        VERTICAL_HIGH   = 0x02
    };
};
