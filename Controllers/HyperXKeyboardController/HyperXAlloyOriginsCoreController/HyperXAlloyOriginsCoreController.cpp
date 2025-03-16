/*---------------------------------------------------------*\
| HyperXAlloyOriginsCoreController.cpp                      |
|                                                           |
|   Driver for HyperX Alloy Origins Core keyboard           |
|                                                           |
|   Volodymyr Nazarchuk (Vavooon)               28 Apr 2021 |
|   Mike White (kamaaina)                       09 Jun 2021 |
|   carlos jordao                               15 Mar 2025 |
|                                                           |
|   This file is part of the OpenRGB project                |
|   SPDX-License-Identifier: GPL-2.0-only                   |
\*---------------------------------------------------------*/

#include <cstring>
#include "HyperXAlloyOriginsCoreController.h"
#include "StringUtils.h"


HyperXAlloyOriginsCoreController::HyperXAlloyOriginsCoreController(hid_device* dev_handle, hid_device_info* dev_info)
{
    dev              = dev_handle;
    location         = dev_info->path;

    /*-----------------------------------------------------*\
    | Get the firmware version from the device info         |
    \*-----------------------------------------------------*/
    char fw_version_buf[8];
    memset(fw_version_buf, '\0', sizeof(fw_version_buf));

    unsigned short version = dev_info->release_number;
    snprintf(fw_version_buf, 8, "%.2X.%.2X", (version & 0xFF00) >> 8, version & 0x00FF);

    firmware_version = fw_version_buf;
}

HyperXAlloyOriginsCoreController::~HyperXAlloyOriginsCoreController()
{
    hid_close(dev);
}

std::string HyperXAlloyOriginsCoreController::GetDeviceLocation()
{
    return("HID " + location);
}

std::string HyperXAlloyOriginsCoreController::GetSerialString()
{
    wchar_t serial_string[128];
    int ret = hid_get_serial_number_string(dev, serial_string, 128);

    if(ret != 0)
    {
        return("");
    }

    return(StringUtils::wstring_to_string(serial_string));
}

std::string HyperXAlloyOriginsCoreController::GetFirmwareVersion()
{
    return(firmware_version);
}

void HyperXAlloyOriginsCoreController::SetBrightness(unsigned int brightness)
{
    unsigned char packet[65];
    memset(packet, 0x00, sizeof(packet));

    packet[1] = 0xA7;
    packet[4] = 0x01;
    packet[5] = brightness;

    hid_write(dev, packet, 65);
}


void HyperXAlloyOriginsCoreController::SetLEDsDirect(std::vector<RGBColor> colors)
{
    /*------------------------------------------------------------------------------*\
    | * Always send 380 bytes to the keyboard, separated into segments of 8 bytes,   |
    | where 6 have data from colors, 2 are zeros for padding.                        |
    | * Each segment is for one color in this sequence: Green, Red and Blue.         |
    | * Yet, it will have a sequence of 6 + 2 zeroes + 6 + 2 zeroes of Greens,       |
    | followed by another equal sequence for Red, then Blue, summing up a segment of |
    | 48 bytes and 12 colors. This is repeated until all colors are sent.            |
    \*------------------------------------------------------------------------------*/
    int offset = 0;
    int rowPos = 0;
    unsigned int color_idx = 0;
    unsigned int colors_size = colors.size();

    unsigned char buf[380];
    memset(buf, 0x00, sizeof(buf));

    /* transfer the colors to buffer */
    while (color_idx < colors_size)
    {
        for(int seg16=0; seg16 < 2 && color_idx < colors_size; seg16++)
        {
            for(int seg8=0; seg8 < 6 && color_idx < colors_size; seg8++)
            {
                buf[rowPos + offset     ] = RGBGetGValue(colors[color_idx]);
                buf[rowPos + offset + 16] = RGBGetRValue(colors[color_idx]);
                buf[rowPos + offset + 32] = RGBGetBValue(colors[color_idx]);
                rowPos++;
                color_idx++;
            }
            /* skip for the 2 padding bytes */
            rowPos += 2;
        }
        /* ended bigger segment of 12 colors, 48 bytes  */
        offset += 48;
        rowPos = 0;
    }

    unsigned int sentBytes   = 0;
    unsigned int bytesToSend = sizeof(buf);
    unsigned int payloadSize = 60;
    unsigned int seq         = 0;

    while(sentBytes < bytesToSend)
    {
        if (bytesToSend - sentBytes < payloadSize)
        {
            payloadSize = bytesToSend - sentBytes;
        }

        unsigned char packet[65];
        memset(packet, 0x00, sizeof(packet));

        packet[1] = 0xA2;
        packet[2] = seq++;
        packet[4] = payloadSize;

        memcpy(&packet[5], &buf[sentBytes], payloadSize);
        hid_write(dev, packet, payloadSize + 5);

        sentBytes += payloadSize;
    }
}
