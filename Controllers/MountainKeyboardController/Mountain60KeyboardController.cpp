/*---------------------------------------------------------*\
| Mountain60KeyboardController.cpp                          |
|                                                           |
|   Driver for Mountain keyboard                            |
|                                                           |
|   Soufian Batta                                  Jan 2025 |
|                                                           |
|   This file is part of the OpenRGB project                |
|   SPDX-License-Identifier: GPL-2.0-only                   |
\*---------------------------------------------------------*/

#include <chrono>
#include <cstring>
#include <thread>
#include "Mountain60KeyboardController.h"
#include "StringUtils.h"


static const unsigned char alive_values[] = { 0x00,0x14,0x2B,0x3C,0x50,0x64,0x78,0x8C,0xA0, 0xB4};
using namespace std::chrono_literals;

Mountain60KeyboardController::Mountain60KeyboardController(hid_device* dev_handle, const char* path)
{
    dev         = dev_handle;
    location    = path;
    Frankenstein();
}

Mountain60KeyboardController::~Mountain60KeyboardController()
{
    hid_close(dev);
}

std::string Mountain60KeyboardController::GetDeviceLocation()
{
    return("HID: " + location);
}

std::string Mountain60KeyboardController::GetSerialString()
{
    wchar_t serial_string[128];
    int ret = hid_get_serial_number_string(dev, serial_string, 128);

    if(ret != 0)
    {
        return("");
    }

    return(StringUtils::wstring_to_string(serial_string));
}

void Mountain60KeyboardController::Keep_Alive(){
    unsigned char stream_control = 0;
    unsigned char usb_buf[MOUNTAIN60_KEYBOARD_USB_BUFFER_SIZE];
    unsigned char usb_buf2[MOUNTAIN60_KEYBOARD_USB_BUFFER_SIZE];
    memset(usb_buf, 0x00, MOUNTAIN60_KEYBOARD_USB_BUFFER_SIZE);
    memset(usb_buf2, 0x00, MOUNTAIN60_KEYBOARD_USB_BUFFER_SIZE);
    stream_control = 0x14;
    usb_buf[0x01] = 0x08; //constant data
    usb_buf[0x02] = 0x46; //constant data
    usb_buf[0x03] = 0x23; //constant data
    usb_buf[0x04] = 0xEA; //constant data
    hid_send_feature_report(dev, usb_buf, MOUNTAIN60_KEYBOARD_USB_BUFFER_SIZE);
    for (int idx = 0; idx < sizeof(alive_values) / sizeof(alive_values[0])  ; ++idx) {
        if (idx == (sizeof(alive_values) / sizeof(alive_values[0]))-1) {
            stream_control = 0x0C;
        }
        memset(usb_buf2, 0x00, MOUNTAIN60_KEYBOARD_USB_BUFFER_SIZE);
        usb_buf2[0x01] = 0x28; //constant data
        usb_buf2[0x02] = 0x46; //constant data
        usb_buf2[0x03] = 0x23; //constant data
        usb_buf2[0x04] = 0xEA; //constant data
        usb_buf2[0x05] = alive_values[idx];
        usb_buf2[0x09] = stream_control;
        hid_send_feature_report(dev, usb_buf2, MOUNTAIN60_KEYBOARD_USB_BUFFER_SIZE);
    }
}

void Mountain60KeyboardController::Frankenstein(){
    unsigned char usb_buf_03[MOUNTAIN60_KEYBOARD_USB_BUFFER_SIZE];
    unsigned char usb_buf_20[MOUNTAIN60_KEYBOARD_USB_BUFFER_SIZE];
    memset(usb_buf_03, 0x00, MOUNTAIN60_KEYBOARD_USB_BUFFER_SIZE);
    memset(usb_buf_20, 0x00, MOUNTAIN60_KEYBOARD_USB_BUFFER_SIZE);
    usb_buf_03[0x02] = 0x46; //constant data
    usb_buf_03[0x03] = 0x23; //constant data
    usb_buf_03[0x04] = 0xEA; //constant data
    usb_buf_20[0x02] = 0x46; //constant data
    usb_buf_20[0x03] = 0x23; //constant data
    usb_buf_20[0x04] = 0xEA; //constant data
    usb_buf_20[0x05] = 0x01; //constant data
    hid_send_feature_report(dev, usb_buf_03, MOUNTAIN60_KEYBOARD_USB_BUFFER_SIZE);
    hid_send_feature_report(dev, usb_buf_20, MOUNTAIN60_KEYBOARD_USB_BUFFER_SIZE);
    std::this_thread::sleep_for(200ms);
}

void Mountain60KeyboardController::PrepareCommand()
{
    unsigned char usb_buf[MOUNTAIN60_KEYBOARD_USB_BUFFER_SIZE];
    Keep_Alive();
    memset(usb_buf, 0x00, MOUNTAIN60_KEYBOARD_USB_BUFFER_SIZE);
    usb_buf[0x01] = 0x30;
    usb_buf[0x02] = 0x46; //constant data
    usb_buf[0x03] = 0x23; //constant data
    usb_buf[0x04] = 0xEA; //constant data
    hid_send_feature_report(dev, usb_buf, MOUNTAIN60_KEYBOARD_USB_BUFFER_SIZE);
    std::this_thread::sleep_for(200ms);
}

void Mountain60KeyboardController::SelectMode(unsigned char mode_idx)
{
    unsigned char usb_buf[MOUNTAIN60_KEYBOARD_USB_BUFFER_SIZE];
    Keep_Alive();
    memset(usb_buf, 0x00, MOUNTAIN60_KEYBOARD_USB_BUFFER_SIZE);
    usb_buf[0x01] = MOUNTAIN60_KEYBOARD_SELECT_MODE_CMD;
    usb_buf[0x02] = 0x46; //constant data
    usb_buf[0x03] = 0x23; //constant data
    usb_buf[0x04] = 0xEA; //constant data
    usb_buf[0x05] = 0x01; //constant data
    usb_buf[0x09] = mode_idx;
    hid_send_feature_report(dev, usb_buf, MOUNTAIN60_KEYBOARD_USB_BUFFER_SIZE);
    SaveData(mode_idx);
    std::this_thread::sleep_for(200ms);
}

void Mountain60KeyboardController::SaveData(unsigned char mode_idx)
{
    unsigned char usb_buf[MOUNTAIN60_KEYBOARD_USB_BUFFER_SIZE];
    Keep_Alive();
    memset(usb_buf, 0x00, MOUNTAIN60_KEYBOARD_USB_BUFFER_SIZE);
    usb_buf[0x01] = MOUNTAIN60_KEYBOARD_SAVE_CMD;
    usb_buf[0x02] = 0x46; //constant data
    usb_buf[0x03] = 0x23; //constant data
    usb_buf[0x04] = 0xEA; //constant data
    usb_buf[0x05] = mode_idx;
    hid_send_feature_report(dev, usb_buf, MOUNTAIN60_KEYBOARD_USB_BUFFER_SIZE);
    std::this_thread::sleep_for(200ms);
}

void Mountain60KeyboardController::SendOffCmd()
{
    /*----------------------------------------------------------------------------------------------------*\
    | IN MOUNTAIN EVEREST 60 THERE IS NO OFF COMAND, INSTEAD, IT USES THE SELECT MODE PASSING THE OFF_MODE |
    \*----------------------------------------------------------------------------------------------------*/
}

unsigned char Mountain60KeyboardController::NormalizeBrightness(unsigned char brightness){
    if (brightness != 0) {
        switch (brightness/25) {
        case 0:
            return 0x19;
            break;
        case 1:
            return 0x32;
            break;
        case 2:
            return 0x4b;
            break;
        default:
            return 0x64;
            break;
        }
    }
    return 0;
}

void Mountain60KeyboardController::SendColorStaticCmd(M60_color_setup setup)
{
    unsigned char usb_buf[MOUNTAIN60_KEYBOARD_USB_BUFFER_SIZE];
    Keep_Alive();
    /*NORMALIZE BRIGHTNESS*/
    setup.brightness = NormalizeBrightness(setup.brightness);

    memset(usb_buf, 0x00, MOUNTAIN60_KEYBOARD_USB_BUFFER_SIZE);
    usb_buf[0x01] = MOUNTAIN60_KEYBOARD_SEND_CMD;
    usb_buf[0x02] = 0x46; //constant data
    usb_buf[0x03] = 0x23; //constant data
    usb_buf[0x04] = 0xEA; //constant data
    usb_buf[0x05] = MOUNTAIN60_KEYBOARD_IDX_STATIC;

    usb_buf[0x07] = 0x32; // constant data
    usb_buf[0x08] = setup.brightness;

    usb_buf[0x0C] = setup.mode.one_color.r;
    usb_buf[0x0D] = setup.mode.one_color.g;
    usb_buf[0x0E] = setup.mode.one_color.b;

    hid_send_feature_report(dev, usb_buf, MOUNTAIN60_KEYBOARD_USB_BUFFER_SIZE);
    SaveData(MOUNTAIN60_KEYBOARD_IDX_STATIC);
    std::this_thread::sleep_for(10ms);
}

void Mountain60KeyboardController::SendColorWaveCmd(M60_color_setup setup)
{
    unsigned char usb_buf[MOUNTAIN60_KEYBOARD_USB_BUFFER_SIZE];
    Keep_Alive();
    /*NORMALIZE BRIGHTNESS*/
    setup.brightness = NormalizeBrightness(setup.brightness);

    memset(usb_buf, 0x00, MOUNTAIN60_KEYBOARD_USB_BUFFER_SIZE);
    usb_buf[0x01] = MOUNTAIN60_KEYBOARD_SEND_CMD;
    usb_buf[0x02] = 0x46; //constant data
    usb_buf[0x03] = 0x23; //constant data
    usb_buf[0x04] = 0xEA; //constant data
    usb_buf[0x05] = MOUNTAIN60_KEYBOARD_IDX_COLOR_WAVE;

    usb_buf[0x07] = setup.speed;
    usb_buf[0x08] = setup.brightness;
    usb_buf[0x0A] = setup.direction;

    switch(setup.color_mode)
    {
    case MOUNTAIN60_KEYBOARD_COLOR_MODE_DUAL:
    {
        usb_buf[0x09] = MOUNTAIN60_KEYBOARD_COLOR_MODE_DUAL;

        usb_buf[0x0C] = setup.mode.two_colors.r1;
        usb_buf[0x0D] = setup.mode.two_colors.g1;
        usb_buf[0x0E] = setup.mode.two_colors.b1;
        usb_buf[0x0F] = setup.mode.two_colors.r2;
        usb_buf[0x10] = setup.mode.two_colors.g2;
        usb_buf[0x11] = setup.mode.two_colors.b2;

    }
    break;

    case MOUNTAIN60_KEYBOARD_COLOR_MODE_SINGLE:
    {
        usb_buf[0x09] = MOUNTAIN60_KEYBOARD_COLOR_MODE_SINGLE;

        usb_buf[0x0C] = setup.mode.two_colors.r1;
        usb_buf[0x0D] = setup.mode.two_colors.g1;
        usb_buf[0x0E] = setup.mode.two_colors.b1;
    }
    break;
    default:
        usb_buf[0x09] = MOUNTAIN60_KEYBOARD_COLOR_MODE_RAINBOW;
        break;
    }

    hid_send_feature_report(dev, usb_buf, MOUNTAIN60_KEYBOARD_USB_BUFFER_SIZE);
    SaveData(MOUNTAIN60_KEYBOARD_IDX_COLOR_WAVE);
    std::this_thread::sleep_for(10ms);
}

void Mountain60KeyboardController::SendColorTornadoCmd(M60_color_setup setup)
{
    unsigned char usb_buf[MOUNTAIN60_KEYBOARD_USB_BUFFER_SIZE];
    Keep_Alive();
    /*NORMALIZE BRIGHTNESS*/
    setup.brightness = NormalizeBrightness(setup.brightness);

    memset(usb_buf, 0x00, MOUNTAIN60_KEYBOARD_USB_BUFFER_SIZE);
    usb_buf[0x01] = MOUNTAIN60_KEYBOARD_SEND_CMD;
    usb_buf[0x02] = 0x46; //constant data
    usb_buf[0x03] = 0x23; //constant data
    usb_buf[0x04] = 0xEA; //constant data
    usb_buf[0x05] = MOUNTAIN60_KEYBOARD_IDX_TORNADO;

    usb_buf[0x07] = setup.speed;
    usb_buf[0x08] = setup.brightness;
    usb_buf[0x0A] = setup.direction;

    switch(setup.color_mode)
    {
    case MOUNTAIN60_KEYBOARD_COLOR_MODE_SINGLE:
    {
        usb_buf[0x09] = MOUNTAIN60_KEYBOARD_COLOR_MODE_SINGLE;

        usb_buf[0x0C] = setup.mode.two_colors.r1;
        usb_buf[0x0D] = setup.mode.two_colors.g1;
        usb_buf[0x0E] = setup.mode.two_colors.b1;
    }
    break;
    default:
        usb_buf[0x09] = MOUNTAIN60_KEYBOARD_COLOR_MODE_SINGLE;
        break;
    }

    hid_send_feature_report(dev, usb_buf, MOUNTAIN60_KEYBOARD_USB_BUFFER_SIZE);
    SaveData(MOUNTAIN60_KEYBOARD_IDX_TORNADO);
    std::this_thread::sleep_for(10ms);
}

void Mountain60KeyboardController::SendColorBreathingCmd( M60_color_setup setup)
{
    unsigned char usb_buf[MOUNTAIN60_KEYBOARD_USB_BUFFER_SIZE];
    Keep_Alive();
    /*NORMALIZE BRIGHTNESS*/
    setup.brightness = NormalizeBrightness(setup.brightness);

    memset(usb_buf, 0x00, MOUNTAIN60_KEYBOARD_USB_BUFFER_SIZE);
    usb_buf[0x01] = MOUNTAIN60_KEYBOARD_SEND_CMD;
    usb_buf[0x02] = 0x46; //constant data
    usb_buf[0x03] = 0x23; //constant data
    usb_buf[0x04] = 0xEA; //constant data
    usb_buf[0x05] = MOUNTAIN60_KEYBOARD_IDX_BREATHING;

    usb_buf[0x07] = setup.speed;
    usb_buf[0x08] = setup.brightness;
    usb_buf[0x0A] = setup.direction;

    switch(setup.color_mode)
    {
    case MOUNTAIN60_KEYBOARD_COLOR_MODE_DUAL:
    {
        usb_buf[0x09] = MOUNTAIN60_KEYBOARD_COLOR_MODE_DUAL;

        usb_buf[0x0C] = setup.mode.two_colors.r1;
        usb_buf[0x0D] = setup.mode.two_colors.g1;
        usb_buf[0x0E] = setup.mode.two_colors.b1;
        usb_buf[0x0F] = setup.mode.two_colors.r2;
        usb_buf[0x10] = setup.mode.two_colors.g2;
        usb_buf[0x11] = setup.mode.two_colors.b2;

    }
    break;

    case MOUNTAIN60_KEYBOARD_COLOR_MODE_SINGLE:
    {
        usb_buf[0x09] = MOUNTAIN60_KEYBOARD_COLOR_MODE_SINGLE;

        usb_buf[0x0C] = setup.mode.two_colors.r1;
        usb_buf[0x0D] = setup.mode.two_colors.g1;
        usb_buf[0x0E] = setup.mode.two_colors.b1;
    }
    break;
    default:
        usb_buf[0x09] = MOUNTAIN60_KEYBOARD_COLOR_MODE_SINGLE;
        break;
    }

    hid_send_feature_report(dev, usb_buf, MOUNTAIN60_KEYBOARD_USB_BUFFER_SIZE);
    SaveData(MOUNTAIN60_KEYBOARD_IDX_BREATHING);
    std::this_thread::sleep_for(10ms);
}

void Mountain60KeyboardController::SendColorMatrixCmd(M60_color_setup setup)
{
    unsigned char usb_buf[MOUNTAIN60_KEYBOARD_USB_BUFFER_SIZE];
    Keep_Alive();
    /*NORMALIZE BRIGHTNESS*/
    setup.brightness = NormalizeBrightness(setup.brightness);

    memset(usb_buf, 0x00, MOUNTAIN60_KEYBOARD_USB_BUFFER_SIZE);
    usb_buf[0x01] = MOUNTAIN60_KEYBOARD_SEND_CMD;
    usb_buf[0x02] = 0x46; //constant data
    usb_buf[0x03] = 0x23; //constant data
    usb_buf[0x04] = 0xEA; //constant data
    usb_buf[0x05] = MOUNTAIN60_KEYBOARD_IDX_MATRIX;

    usb_buf[0x07] = setup.speed;
    usb_buf[0x08] = setup.brightness;

    usb_buf[0x0C] = setup.mode.one_color.r;
    usb_buf[0x0D] = setup.mode.one_color.g;
    usb_buf[0x0E] = setup.mode.one_color.b;
    usb_buf[0x0F] = setup.mode.two_colors.r2;
    usb_buf[0x10] = setup.mode.two_colors.g2;
    usb_buf[0x11] = setup.mode.two_colors.b2;

    hid_send_feature_report(dev, usb_buf, MOUNTAIN60_KEYBOARD_USB_BUFFER_SIZE);
    SaveData(MOUNTAIN60_KEYBOARD_IDX_MATRIX);
    std::this_thread::sleep_for(10ms);
}

void Mountain60KeyboardController::SendColorYetiCmd(M60_color_setup setup)
{
    unsigned char usb_buf[MOUNTAIN60_KEYBOARD_USB_BUFFER_SIZE];
    Keep_Alive();
    /*NORMALIZE BRIGHTNESS*/
    setup.brightness = NormalizeBrightness(setup.brightness);

    memset(usb_buf, 0x00, MOUNTAIN60_KEYBOARD_USB_BUFFER_SIZE);
    usb_buf[0x01] = MOUNTAIN60_KEYBOARD_SEND_CMD;
    usb_buf[0x02] = 0x46; //constant data
    usb_buf[0x03] = 0x23; //constant data
    usb_buf[0x04] = 0xEA; //constant data
    usb_buf[0x05] = MOUNTAIN60_KEYBOARD_IDX_YETI;

    usb_buf[0x07] = setup.speed;
    usb_buf[0x08] = setup.brightness;

    usb_buf[0x0C] = setup.mode.one_color.r;
    usb_buf[0x0D] = setup.mode.one_color.g;
    usb_buf[0x0E] = setup.mode.one_color.b;
    usb_buf[0x0F] = setup.mode.two_colors.r2;
    usb_buf[0x10] = setup.mode.two_colors.g2;
    usb_buf[0x11] = setup.mode.two_colors.b2;

    hid_send_feature_report(dev, usb_buf, MOUNTAIN60_KEYBOARD_USB_BUFFER_SIZE);
    SaveData(MOUNTAIN60_KEYBOARD_IDX_YETI);
    std::this_thread::sleep_for(10ms);
}

void Mountain60KeyboardController::SendColorReactiveCmd(M60_color_setup setup)
{
    unsigned char usb_buf[MOUNTAIN60_KEYBOARD_USB_BUFFER_SIZE];
    Keep_Alive();
    /*NORMALIZE BRIGHTNESS*/
    setup.brightness = NormalizeBrightness(setup.brightness);

    memset(usb_buf, 0x00, MOUNTAIN60_KEYBOARD_USB_BUFFER_SIZE);
    usb_buf[0x01] = MOUNTAIN60_KEYBOARD_SEND_CMD;
    usb_buf[0x02] = 0x46; //constant data
    usb_buf[0x03] = 0x23; //constant data
    usb_buf[0x04] = 0xEA; //constant data
    usb_buf[0x05] = MOUNTAIN60_KEYBOARD_IDX_REACTIVE;

    usb_buf[0x07] = setup.speed;
    usb_buf[0x08] = setup.brightness;

    usb_buf[0x0C] = setup.mode.one_color.r;
    usb_buf[0x0D] = setup.mode.one_color.g;
    usb_buf[0x0E] = setup.mode.one_color.b;
    usb_buf[0x0F] = setup.mode.two_colors.r2;
    usb_buf[0x10] = setup.mode.two_colors.g2;
    usb_buf[0x11] = setup.mode.two_colors.b2;

    hid_send_feature_report(dev, usb_buf, MOUNTAIN60_KEYBOARD_USB_BUFFER_SIZE);
    SaveData(MOUNTAIN60_KEYBOARD_IDX_REACTIVE);
    std::this_thread::sleep_for(10ms);
}

void Mountain60KeyboardController::SendDirectStartPacketCmd(unsigned char brightness)
{
    unsigned char usb_buf[MOUNTAIN60_KEYBOARD_USB_BUFFER_SIZE];
    Keep_Alive();
    brightness = NormalizeBrightness(brightness);

    memset(usb_buf, 0x00, MOUNTAIN60_KEYBOARD_USB_BUFFER_SIZE);
    usb_buf[0x01] = MOUNTAIN60_KEYBOARD_START_DIRECT_CMD;
    usb_buf[0x02] = 0x46; //constant data
    usb_buf[0x03] = 0x23; //constant data
    usb_buf[0x04] = 0xEA; //constant data
    usb_buf[0x05] = brightness;
    usb_buf[0x06] = 0xC0;
    hid_send_feature_report(dev, usb_buf, MOUNTAIN60_KEYBOARD_USB_BUFFER_SIZE);
    std::this_thread::sleep_for(10ms);
}

void Mountain60KeyboardController::SendDirectPacketCmd(unsigned char stream_control, unsigned char *data, unsigned int data_size)
{
    unsigned char usb_buf[MOUNTAIN60_KEYBOARD_USB_BUFFER_SIZE];
    memset(usb_buf, 0x00, MOUNTAIN60_KEYBOARD_USB_BUFFER_HEADER_SIZE);
    usb_buf[0x01] = MOUNTAIN60_KEYBOARD_MAP_DIRECT_CMD;
    usb_buf[0x02] = 0x46; //constant data
    usb_buf[0x03] = 0x23; //constant data
    usb_buf[0x04] = 0xEA; //constant data
    usb_buf[0x05] = stream_control;

    if(data_size <= MOUNTAIN60_KEYBOARD_USB_MAX_DIRECT_PAYLOAD_SIZE)
    {
        memcpy(&usb_buf[MOUNTAIN60_KEYBOARD_USB_BUFFER_HEADER_SIZE],data,data_size);
        if(data_size < MOUNTAIN60_KEYBOARD_USB_MAX_DIRECT_PAYLOAD_SIZE)
        {
            memset(&usb_buf[MOUNTAIN60_KEYBOARD_USB_BUFFER_HEADER_SIZE + data_size],0x00,MOUNTAIN60_KEYBOARD_USB_MAX_DIRECT_PAYLOAD_SIZE-data_size);
        }
        hid_send_feature_report(dev, usb_buf, MOUNTAIN60_KEYBOARD_USB_BUFFER_SIZE);
        std::this_thread::sleep_for(5ms);
    }
}

void Mountain60KeyboardController::SendDirectPacketFinishCmd()
{
    unsigned char usb_buf[MOUNTAIN60_KEYBOARD_USB_BUFFER_SIZE];
    memset(usb_buf, 0x00, MOUNTAIN60_KEYBOARD_USB_BUFFER_SIZE);
    usb_buf[0x01] = MOUNTAIN60_KEYBOARD_END_DIRECT_CMD;
    usb_buf[0x02] = 0x46; //constant data
    usb_buf[0x03] = 0x23; //constant data
    usb_buf[0x04] = 0xEA; //constant data
    hid_send_feature_report(dev, usb_buf, MOUNTAIN60_KEYBOARD_USB_BUFFER_SIZE);
    std::this_thread::sleep_for(10ms);
}

void Mountain60KeyboardController::SendDirect(bool quick_mode, unsigned char brightness, unsigned char *color_data, unsigned int data_size)
{
    static bool first_call = true;
    static unsigned char prv_buffer[MOUNTAIN60_KEYBOARD_TRANSFER_BUFFER_SIZE] = {0};

    unsigned char *data_ptr     = color_data;
    unsigned char *prv_data_ptr = prv_buffer;
    unsigned int  data_len      = data_size;
    unsigned char stream_control_flag = 0x0a;
    Keep_Alive();
    if(MOUNTAIN60_KEYBOARD_TRANSFER_BUFFER_SIZE >= data_len)
    {
        if(!quick_mode)
        {
            SendDirectStartPacketCmd(brightness);
            stream_control_flag = 0x0e;
        }
        while(data_len>0)
        {
            if(data_len >= MOUNTAIN60_KEYBOARD_USB_MAX_DIRECT_PAYLOAD_SIZE)
            {
                if(first_call || !quick_mode || memcmp(data_ptr,prv_data_ptr,MOUNTAIN60_KEYBOARD_USB_MAX_DIRECT_PAYLOAD_SIZE))
                {
                    Mountain60KeyboardController::SendDirectPacketCmd(stream_control_flag,data_ptr,MOUNTAIN60_KEYBOARD_USB_MAX_DIRECT_PAYLOAD_SIZE);
                    memcpy(prv_data_ptr,data_ptr,MOUNTAIN60_KEYBOARD_USB_MAX_DIRECT_PAYLOAD_SIZE);
                }
                data_ptr        += MOUNTAIN60_KEYBOARD_USB_MAX_DIRECT_PAYLOAD_SIZE;
                prv_data_ptr    += MOUNTAIN60_KEYBOARD_USB_MAX_DIRECT_PAYLOAD_SIZE;
                data_len        -= MOUNTAIN60_KEYBOARD_USB_MAX_DIRECT_PAYLOAD_SIZE;
            }
            else
            {
                unsigned char stream_control_flag = 0x0A;
                if(first_call || !quick_mode || memcmp(data_ptr,prv_data_ptr,data_len))
                {
                    Mountain60KeyboardController::SendDirectPacketCmd(stream_control_flag,data_ptr,data_len);
                    memcpy(prv_data_ptr,data_ptr,data_len);
                }
                data_len = 0;
            }
        }
        if(!quick_mode)
        {
            SendDirectPacketFinishCmd();
        }
        if (first_call)
        {
            first_call = false;
        }
        SaveData(MOUNTAIN60_KEYBOARD_IDX_CUSTOM);
    }
}
