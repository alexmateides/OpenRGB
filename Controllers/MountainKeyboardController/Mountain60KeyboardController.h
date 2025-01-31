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


/*-----------------------------------------------------*\
| Mountain vendor ID                                    |
\*-----------------------------------------------------*/
#define MOUNTAIN60_VID                        0x3282
/*-----------------------------------------------------*\
| Everest keyboard product IDs                          |
\*-----------------------------------------------------*/
#define MOUNTAIN60_EVEREST_60_PID             0x0005

/*-----------------------------------------------------*\
| Everest 60 keyboard Interface - Usage - Usage Page    |
\*-----------------------------------------------------*/


#define MOUNTAIN60_EVEREST_60_INTERFACE       2
#define MOUNTAIN60_EVEREST_60_U               0x01
#define MOUNTAIN60_EVEREST_60_UP              0xffff


#define MOUNTAIN60_KEYBOARD_MAX_TRANSFER_COLORS           191
#define MOUNTAIN60_KEYBOARD_TRANSFER_BUFFER_SIZE          (4*MOUNTAIN60_KEYBOARD_MAX_TRANSFER_COLORS)

#define MOUNTAIN60_KEYBOARD_USB_BUFFER_SIZE                65
#define MOUNTAIN60_KEYBOARD_USB_BUFFER_HEADER_SIZE          9
#define MOUNTAIN60_KEYBOARD_USB_MAX_DIRECT_PAYLOAD_SIZE    \
(MOUNTAIN60_KEYBOARD_USB_BUFFER_SIZE-MOUNTAIN60_KEYBOARD_USB_BUFFER_HEADER_SIZE)

    enum
{
    MOUNTAIN60_KEYBOARD_SELECT_MODE_CMD       = 0x16,
    MOUNTAIN60_KEYBOARD_SEND_CMD              = 0x17,
    MOUNTAIN60_KEYBOARD_SAVE_CMD              = 0x1A,
    MOUNTAIN60_KEYBOARD_START_DIRECT_CMD      = 0x34,
    MOUNTAIN60_KEYBOARD_MAP_DIRECT_CMD        = 0x35,
    MOUNTAIN60_KEYBOARD_END_DIRECT_CMD        = 0x36
};

enum
{
    MOUNTAIN60_KEYBOARD_SEND_COLOR_DATA_CMD   = 0x46,
    MOUNTAIN60_KEYBOARD_SEND_COLOR_EDGE_CMD   = 0x2D,
    MOUNTAIN60_KEYBOARD_CONFIRM_CMD           = 0xA0
};

enum
{
    MOUNTAIN60_KEYBOARD_STATIC_MSG            = 0x00,
    MOUNTAIN60_KEYBOARD_COLOR_WAVE_MSG        = 0x04,
    MOUNTAIN60_KEYBOARD_TORNADO_MSG           = 0x07,
    MOUNTAIN60_KEYBOARD_BREATHING_MSG         = 0x01,
    MOUNTAIN60_KEYBOARD_REACTIVE_MSG          = 0x03,
    MOUNTAIN60_KEYBOARD_MATRIX_MSG            = 0x09,
    MOUNTAIN60_KEYBOARD_CUSTOM_MSG            = 0x0A,
    MOUNTAIN60_KEYBOARD_OFF_MSG               = 0x0C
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

#define  MOUNTAIN60_KEYBOARD_SAVE_MAGIC1  0x55

typedef struct
{
    unsigned char color_mode;
    unsigned char brightness;
    unsigned char speed;
    unsigned char direction;

    union
    {
        struct
        {
            unsigned char r;
            unsigned char g;
            unsigned char b;
        } one_color;
        struct
        {
            unsigned char r1;
            unsigned char g1;
            unsigned char b1;
            unsigned char r2;
            unsigned char g2;
            unsigned char b2;
        } two_colors;
    } mode;
} M60_color_setup;


class Mountain60KeyboardController
{
public:
    Mountain60KeyboardController(hid_device* dev_handle, const char* path);
    ~Mountain60KeyboardController();

    std::string     GetDeviceLocation();
    std::string     GetSerialString();

<<<<<<< HEAD
    void Keep_Alive();
    void SendOffCmd();
=======
    void Frankenstein();
    void Keep_Alive();
    void SendOffCmd();
    void PrepareCommand();
>>>>>>> 6273a68394045beae7cd4566be57e5f640218ebf
    void SendColorStaticCmd(M60_color_setup setup);
    void SendColorWaveCmd(M60_color_setup setup);
    void SendColorTornadoCmd(M60_color_setup setup);
    void SendColorBreathingCmd(M60_color_setup setup);
    void SendColorMatrixCmd(M60_color_setup setup);
    void SendColorReactiveCmd(M60_color_setup setup);
    void SendColorYetiCmd(M60_color_setup setup);

    unsigned char NormalizeBrightness(unsigned char brightness);

<<<<<<< HEAD
    void SendDirect(bool quick_mode, unsigned char brightness,unsigned char* color_data, unsigned int color_count);

    void UnlockUpdates();
    void LockUpdates();
=======
    void SendDirect(bool quick_mode, unsigned char brightness, unsigned char *color_data, unsigned int color_count);

>>>>>>> 6273a68394045beae7cd4566be57e5f640218ebf

    void SaveData(unsigned char mode_idx);
    void SelectMode(unsigned char mode_idx);

private:
    void SendDirectStartPacketCmd(unsigned char brightness);
    void SendDirectPacketCmd(unsigned char stream_control, unsigned char *data, unsigned int data_size);
    void SendDirectPacketFinishCmd();

    hid_device*             dev;
    std::string             location;
<<<<<<< HEAD
    std::atomic<bool>       update_keyboard;
=======
>>>>>>> 6273a68394045beae7cd4566be57e5f640218ebf
};
