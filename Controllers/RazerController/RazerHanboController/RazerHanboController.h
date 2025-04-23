/*---------------------------------------------------------*\
| RazerHanboController.h                                    |
|                                                           |
|   Driver for Razer Hanbo devices                          |
|                                                           |
|   Joseph East (dripsnek)                      12 Apr 2025 |
|                                                           |
|   This file is part of the OpenRGB project                |
|   SPDX-License-Identifier: GPL-2.0-only                   |
\*---------------------------------------------------------*/

#pragma once

#include <string>
#include <hidapi.h>
#include "RGBController.h"

/*---------------------------------------------------------*\
| Struct packing macro for GCC and MSVC                     |
\*---------------------------------------------------------*/
#ifdef __GNUC__
#define PACK( __Declaration__ ) __Declaration__ __attribute__((__packed__))
#endif

#ifdef _MSC_VER
#define PACK( __Declaration__ ) __pragma( pack(push, 1) ) __Declaration__ __pragma( pack(pop))
#endif

/*---------------------------------------------------------*\
| Windows requires a dummy byte to generate a valid report. |
| Linux hidapi doesn't, but appears to tolerate it.         |
| Requests start from report_id[1] to facilitate this.      |
| Responses start normally from report_id[0].               |
\*---------------------------------------------------------*/
PACK(struct razer_hanbo_report
{
    unsigned char report_id[2];
    unsigned char arguments[63];
});

enum
{
    MIN_BRIGHTNESS          = 0x00,
    MAX_BRIGHTNESS          = 0x64,
};

enum
{
    PUMP,
    FAN1,
    FAN2,
    FAN3
};

class RazerHanboController
{
public:
    RazerHanboController(hid_device* dev_handle, const char* path, unsigned short pid, std::string dev_name);
    ~RazerHanboController();

    unsigned int            GetDeviceIndex();
    device_type             GetDeviceType();
    std::string             GetDeviceLocation();
    std::string             GetFirmwareString();
    std::string             GetSerialString();
    std::string             GetName();
    void                    SetDirectMode();
    void                    SetModeOff();
    void                    SetModeSpectrumCycle();
    void                    SetZoneLeds(int zone_idc, const zone& input_zone);
    void                    SetBrightness(int zone, unsigned int brightness);

private:
    hid_device*             dev;
    unsigned short          dev_pid;

    /*---------------------------------------------------------*\
    | Device information strings                                |
    \*---------------------------------------------------------*/
    std::string             firmware_version;
    std::string             serial_string;
    std::string             location;
    std::string             name;

    /*---------------------------------------------------------*\
    | Index of device in Razer device list                      |
    \*---------------------------------------------------------*/
    unsigned int            device_index;

    /*---------------------------------------------------------*\
    | Private functions                                         |
    \*---------------------------------------------------------*/
    razer_hanbo_report      razer_hanbo_create_report(unsigned char report_id);
    void                    GetFirmware();
    int                     UsbReceive(razer_hanbo_report* report);
    int                     UsbSend(razer_hanbo_report* report);
};
