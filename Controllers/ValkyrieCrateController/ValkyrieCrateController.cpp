/*---------------------------------------------------------*\
| ValkyrieCrateController.cpp                               |
|                                                           |
|   Driver for Valkyrie keyboard                            |
|                                                           |
|   Nollie (Nuonuo)                             06 Dec 2023 |
|   Bartholomew Ho (imnotmental)                01 Feb 2024 |
|                                                           |
|   This file is part of the OpenRGB project                |
|   SPDX-License-Identifier: GPL-2.0-only                   |
\*---------------------------------------------------------*/

#include <hidapi.h>
#include "ValkyrieCrateController.h"
#include <cstring>
#include "LogManager.h"
#include "StringUtils.h"

ValkyrieCrateController::ValkyrieCrateController(hid_device* dev_handle, const char* path, const unsigned short pid, const int interface) :
    dev(dev_handle),
    location(path),
    usb_pid(pid),
    interface_num(interface),
    current_mode(0),
    current_speed(0),
    current_direction(0),
    current_brightness(0)
{
}

ValkyrieCrateController::~ValkyrieCrateController()
{
    if(dev)
    {
        hid_close(dev);
    }
}

std::string ValkyrieCrateController::GetDeviceLocation()
{
    return("HID: " + location);
}

std::string ValkyrieCrateController::GetSerialString()
{
    wchar_t serial_string[128];
    int ret = hid_get_serial_number_string(dev, serial_string, 128);

    if(ret != 0)
    {
        return("");
    }

    return(StringUtils::wstring_to_string(serial_string));
}

unsigned short ValkyrieCrateController::GetUSBPID()
{
    return(usb_pid);
}

int ValkyrieCrateController::GetInterfaceNum()
{
    return(interface_num);
}

void ValkyrieCrateController::SetLEDs(unsigned char* colors)
{
    if(dev)
    {
        unsigned char usb_buf[65];
        memset(usb_buf, 0x00, sizeof(usb_buf));
        
        usb_buf[0] = 0x00;    // Report ID
        usb_buf[1] = 0x5A;    // Start byte
        usb_buf[2] = 0x04;    // Command byte - Set LED colors
        memcpy(&usb_buf[3], colors, 60);  // Copy color data
        usb_buf[64] = 0xA5;   // End byte
        
        hid_write(dev, usb_buf, 65);
    }
}

void ValkyrieCrateController::SetMode(unsigned char mode, unsigned char speed)
{
    // 保持现有的方向和亮度值
    SetMode(mode, speed, current_direction, current_brightness);
}

void ValkyrieCrateController::SetMode(unsigned char mode, unsigned char speed, unsigned char direction, unsigned char brightness)
{
    if(dev)
    {
        unsigned char usb_buf[65];
        memset(usb_buf, 0x00, sizeof(usb_buf));
        
        usb_buf[0] = 0x00;    // Report ID
        usb_buf[1] = 0x5A;    // Start byte
        usb_buf[2] = 0x02;    // Command byte
        usb_buf[3] = mode;    // Mode
        usb_buf[4] = speed;   // Speed value (第四字节是速度值)
        usb_buf[64] = 0xA5;   // End byte
        
        hid_write(dev, usb_buf, 65);
    }
    
    // 保存当前设置
    current_mode = mode;
    current_speed = speed;
    current_direction = direction;
    current_brightness = brightness;
}

void ValkyrieCrateController::SetModeColor(unsigned char red, unsigned char green, unsigned char blue)
{
    if(dev)
    {
        unsigned char color_buf[65];
        memset(color_buf, 0x00, sizeof(color_buf));
        
        color_buf[0] = 0x00;    // Report ID
        color_buf[1] = 0x5A;    // Start byte
        color_buf[2] = 0x03;    // Command byte - Set mode color
        color_buf[3] = red;
        color_buf[4] = green;
        color_buf[5] = blue;
        color_buf[64] = 0xA5;   // End byte
        
        hid_write(dev, color_buf, 65);
    }
}

void ValkyrieCrateController::SetBrightness(unsigned char brightness_value)
{
    unsigned char usb_buf[65];
    memset(usb_buf, 0x00, sizeof(usb_buf));

    usb_buf[0] = 0x00;    // Report ID
    usb_buf[1] = 0x5A;    // Start byte
    usb_buf[2] = 0x05;    // 尝试使用不同的命令字节
    usb_buf[3] = brightness_value;  // Brightness value
    usb_buf[64] = 0xA5;   // End byte

    LOG_DEBUG("[YKRGB] Setting brightness: %02X", brightness_value);
    int result = hid_write(dev, usb_buf, 65);
    LOG_DEBUG("[YKRGB] HID write result: %d", result);

    if(result == 65)
    {
        current_brightness = brightness_value;
    }
}

void ValkyrieCrateController::SetDirection(unsigned char direction_value)
{
    unsigned char usb_buf[65];
    memset(usb_buf, 0x00, sizeof(usb_buf));

    usb_buf[0] = 0x00;    // Report ID
    usb_buf[1] = 0x5A;    // Start byte
    usb_buf[2] = 0x06;    // 尝试使用不同的命令字节
    usb_buf[3] = direction_value;  // Direction value
    usb_buf[64] = 0xA5;   // End byte

    LOG_DEBUG("[YKRGB] Setting direction: %02X", direction_value);
    int result = hid_write(dev, usb_buf, 65);
    LOG_DEBUG("[YKRGB] HID write result: %d", result);

    if(result == 65)
    {
        current_direction = direction_value;
    }
}

void ValkyrieCrateController::SaveSettings()
{
    if(dev)
    {
        unsigned char usb_buf[65];
        memset(usb_buf, 0x00, sizeof(usb_buf));
        
        usb_buf[0] = 0x00;    // Report ID
        usb_buf[1] = 0x5A;    // Start byte
        usb_buf[2] = 0x07;    // Command byte - Save settings
        usb_buf[64] = 0xA5;   // End byte
        
        hid_write(dev, usb_buf, 65);
    }
}

