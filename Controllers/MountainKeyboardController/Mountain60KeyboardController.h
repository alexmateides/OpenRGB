/*---------------------------------------------------------*\
| MountainKeyboardController.h                              |
|                                                           |
|   Driver for Mountain keyboard                            |
|                                                           |
|   Wojciech Lazarski                              Jan 2023 |
|                                                           |
|   This file is part of the OpenRGB project                |
|   SPDX-License-Identifier: GPL-2.0-only                   |
\*---------------------------------------------------------*/

#pragma once

#include <string>
#include <hidapi.h>
#include "RGBController.h"

/*---------------------------------------------------------------*\
| Mountain vendor ID                                              |
\*---------------------------------------------------------------*/
#define MOUNTAIN60_VID                                      0x3282

/*----------------------------------------------------------------*\
| Everest keyboard Connection IDs                                  |
\*----------------------------------------------------------------*/
#define MOUNTAIN60_EVEREST_60_PID                           0x0005
#define MOUNTAIN60_EVEREST_60_INTERFACE                     2
#define MOUNTAIN60_EVEREST_60_U                             0x01
#define MOUNTAIN60_EVEREST_60_UP                            0xffff

#define MOUNTAIN60_KEYBOARD_MAX_TRANSFER_COLORS             191
#define MOUNTAIN60_KEYBOARD_TRANSFER_BUFFER_SIZE            (4*MOUNTAIN60_KEYBOARD_MAX_TRANSFER_COLORS)

#define MOUNTAIN60_KEYBOARD_USB_BUFFER_SIZE                 65
#define MOUNTAIN60_KEYBOARD_USB_BUFFER_HEADER_SIZE          9

#define MOUNTAIN60_KEYBOARD_USB_MAX_DIRECT_PAYLOAD_SIZE     \
(MOUNTAIN60_KEYBOARD_USB_BUFFER_SIZE-MOUNTAIN60_KEYBOARD_USB_BUFFER_HEADER_SIZE)

    enum
{
    MOUNTAIN60_KEYBOARD_CHECK_NUMPAD          = 0x08,
    MOUNTAIN60_KEYBOARD_SELECT_MODE_CMD       = 0x16,
    MOUNTAIN60_KEYBOARD_SEND_CMD              = 0x17,
    MOUNTAIN60_KEYBOARD_START_DIRECT_CMD      = 0x34,
    MOUNTAIN60_KEYBOARD_MAP_DIRECT_CMD        = 0x35,
    MOUNTAIN60_KEYBOARD_END_DIRECT_CMD        = 0x36,
    MOUNTAIN60_KEYBOARD_SAVE_CMD              = 0x1A,
};

enum
{
    MOUNTAIN60_KEYBOARD_IDX_STATIC            = 0x01,
    MOUNTAIN60_KEYBOARD_IDX_COLOR_WAVE        = 0x02,
    MOUNTAIN60_KEYBOARD_IDX_TORNADO           = 0x03,
    MOUNTAIN60_KEYBOARD_IDX_BREATHING         = 0x04,
    MOUNTAIN60_KEYBOARD_IDX_REACTIVE          = 0x05,
    MOUNTAIN60_KEYBOARD_IDX_MATRIX            = 0x06,
    MOUNTAIN60_KEYBOARD_IDX_CUSTOM            = 0x07,
    MOUNTAIN60_KEYBOARD_IDX_YETI              = 0x08,
    MOUNTAIN60_KEYBOARD_IDX_OFF               = 0x09,
    MOUNTAIN60_KEYBOARD_IDX_INVALID           = 0xFF,
};

enum
{
    MOUNTAIN60_KEYBOARD_COLOR_MODE_RAINBOW    = 0x02,
    MOUNTAIN60_KEYBOARD_COLOR_MODE_SINGLE     = 0x00,
    MOUNTAIN60_KEYBOARD_COLOR_MODE_DUAL       = 0x10
};

enum
{
    MOUNTAIN60_KEYBOARD_DIRECTION_UP          = 0x06,
    MOUNTAIN60_KEYBOARD_DIRECTION_DOWN        = 0x02,
    MOUNTAIN60_KEYBOARD_DIRECTION_LEFT        = 0x04,
    MOUNTAIN60_KEYBOARD_DIRECTION_RIGHT       = 0x00,
    MOUNTAIN60_KEYBOARD_DIRECTION_ANTICLK     = 0x0A,
    MOUNTAIN60_KEYBOARD_DIRECTION_CLK         = 0x09,
};

enum
{
    MOUNTAIN60_KEYBOARD_NO_MUMPAD             = 0x00,
    MOUNTAIN60_KEYBOARD_NUMPAD_RIGHT          = 0x02,
    MOUNTAIN60_KEYBOARD_NUMPAD_LEFT           = 0x01
};

static const unsigned char mountain60_static_values     [5] = { 0x00,  0x19,  0x32,  0x4b,  0x64};


class Mountain60KeyboardController
{
public:
    Mountain60KeyboardController(hid_device* dev_handle, const char* path);
    ~Mountain60KeyboardController();

    const char*     GetPath();
    std::string     GetSerialString();
    std::string     GetDeviceLocation();

    void            UpdateData();
    void            SaveData(unsigned char mode_idx);
    void            SelectMode(unsigned char mode_idx);
    void            SetDevice(hid_device * new_device);
    void            SendModeDetails(const mode* current_mode);
    void            SendDirect(bool quick_mode, unsigned int brightness,unsigned char* color_data, unsigned int color_count);

private:
    unsigned char ConvertDirection(unsigned int direction, bool rotation);

    void            SendDirectStartPacketCmd(unsigned int brightness);
    void            SendDirectPacketCmd(unsigned char stream_control, unsigned char *data, unsigned int data_size);
    void            SendDirectPacketFinishCmd();

    hid_device*     dev;
    std::string     location;
};
