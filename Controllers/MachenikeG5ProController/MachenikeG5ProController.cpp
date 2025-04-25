/*---------------------------------------------------------*\
| MachenikeG5ProController.cpp                              |
|                                                           |
|   Driver for Machenike G5 Pro Gaming Controller           |
|                                                           |
|   Soufian Batta                                  Feb 2025 |
|                                                           |
|   This file is part of the OpenRGB project                |
|   SPDX-License-Identifier: GPL-2.0-only                   |
\*---------------------------------------------------------*/

#include "MachenikeG5ProController.h"
#include <cstring>
#include "StringUtils.h"

using namespace std::chrono_literals;

MachenikeG5ProController::MachenikeG5ProController(hid_device* dev_handle, const char* path)
{
    dev         = dev_handle;
    location    = path;
}

MachenikeG5ProController::~MachenikeG5ProController()
{
    hid_close(dev);
}

std::string MachenikeG5ProController::GetDeviceLocation()
{
    return("HID: " + location);
}

const char* MachenikeG5ProController::GetPath()
{
    return location.c_str();
}

std::string MachenikeG5ProController::GetSerialString()
{
    wchar_t serial_string[128];
    int ret = hid_get_serial_number_string(dev, serial_string, 128);

    if(ret != 0)
    {
        return("");
    }

    return(StringUtils::wstring_to_string(serial_string));
}

void MachenikeG5ProController::SetDevice(hid_device* new_device)
{
    hid_close(dev);
    dev = new_device;
}

void MachenikeG5ProController::SendStartCommand()
{
    unsigned char usb_buf[MACHENIKEG5PRO_USB_BUFFER_SIZE];
    memset(usb_buf, 0x00, MACHENIKEG5PRO_USB_BUFFER_SIZE);

    usb_buf[0x01] = 0x05; //constant data
    usb_buf[0x02] = 0x04; //constant data
    usb_buf[0x03] = 0x5D; //constant data
    usb_buf[0x04] = 0x01; //constant data
    usb_buf[0x05] = 0x01; //constant data

    hid_write(dev, usb_buf, MACHENIKEG5PRO_USB_BUFFER_SIZE);
}

void MachenikeG5ProController::SetColorCommand(RGBColor color)
{
    unsigned char usb_buf[MACHENIKEG5PRO_USB_BUFFER_SIZE];
    memset(usb_buf, 0x00, MACHENIKEG5PRO_USB_BUFFER_SIZE);

    usb_buf[0x01] = 0x05; //constant data
    usb_buf[0x02] = 0x08; //constant data
    usb_buf[0x03] = 0x4B; //constant data
    usb_buf[0x04] = 0x01; //constant data
    usb_buf[0x05] = 0x01; //constant data
    usb_buf[0x09] = 0x01; //constant data

    usb_buf[0x06] = RGBGetRValue(color);
    usb_buf[0x07] = RGBGetGValue(color);
    usb_buf[0x08] = RGBGetBValue(color);

    hid_write(dev, usb_buf, MACHENIKEG5PRO_USB_BUFFER_SIZE);
}

void MachenikeG5ProController::SetBrightness(unsigned int brightness)
{
    unsigned char usb_buf[MACHENIKEG5PRO_USB_BUFFER_SIZE];
    memset(usb_buf, 0x00, MACHENIKEG5PRO_USB_BUFFER_SIZE);

    usb_buf[0x01] = 0x05; //constant data
    usb_buf[0x02] = 0x09; //constant data
    usb_buf[0x03] = 0x4C; //constant data
    usb_buf[0x04] = 0x01; //constant data
    usb_buf[0x05] = 0x01; //constant data
    usb_buf[0x07] = 0x05; //constant data
    usb_buf[0x0A] = 0x01; //constant data

    usb_buf[0x06] = brightness;

    hid_write(dev, usb_buf, MACHENIKEG5PRO_USB_BUFFER_SIZE);
}

void MachenikeG5ProController::SendEndCommand()
{
    unsigned char usb_buf[MACHENIKEG5PRO_USB_BUFFER_SIZE];
    memset(usb_buf, 0x00, MACHENIKEG5PRO_USB_BUFFER_SIZE);

    usb_buf[0x01] = 0x05; //constant data
    usb_buf[0x02] = 0x03; //constant data
    usb_buf[0x03] = 0x34; //constant data
    usb_buf[0x04] = 0x01; //constant data

    hid_write(dev, usb_buf, MACHENIKEG5PRO_USB_BUFFER_SIZE);
}

void MachenikeG5ProController::SendDirect(const mode* direct)
{
    SendStartCommand();
    SetColorCommand(direct->colors[0]);
    SetBrightness(direct->brightness);
    SendEndCommand();
    std::this_thread::sleep_for(100ms);
}
