/*---------------------------------------------------------*\
| CorsairCommanderCoreXTController.h                        |
|                                                           |
|   Driver for Corsair Commander Core XT                    |
|                                                           |
|   Nikola Jurkovic (jurkovic.nikola)           15 Aug 2025 |
|                                                           |
|   This file is part of the OpenRGB project                |
|   SPDX-License-Identifier: GPL-2.0-only                   |
\*---------------------------------------------------------*/

#pragma once

#include <chrono>
#include <vector>
#include <hidapi.h>

#include "DeviceGuardManager.h"
#include "RGBController.h"
#include "SettingsManager.h"
#include "ResourceManager.h"

#define CORSAIR_COMMANDER_CORE_XT_PACKET_SIZE               385
#define CORSAIR_COMMANDER_CORE_XT_PACKET_HEADER             2
#define CORSAIR_COMMANDER_CORE_XT_SLEEP_TIME_MS             500
#define CORSAIR_COMMANDER_CORE_XT_PORT_COUNT                6
#define CORSAIR_COMMANDER_CORE_XT_MAX_SIZE_PER_PACKET       381

/*-----------------------------------------------------*\
| Command codes                                         |
\*-----------------------------------------------------*/
#define CORSAIR_COMMANDER_CORE_XT_CMD_FIRMWARE              {0x02, 0x13}
#define CORSAIR_COMMANDER_CORE_XT_CMD_SOFTWARE_MODE         {0x01, 0x03, 0x00, 0x02}
#define CORSAIR_COMMANDER_CORE_XT_CMD_HARDWARE_MODE         {0x01, 0x03, 0x00, 0x01}
#define CORSAIR_COMMANDER_CORE_XT_CMD_WRITE_COLOR           {0x06, 0x00}
#define CORSAIR_COMMANDER_CORE_XT_CMD_WRITE_COLOR_NEXT      {0x07, 0x00}
#define CORSAIR_COMMANDER_CORE_XT_CMD_OPEN_ENDPOINT         {0x0D, 0x01}
#define CORSAIR_COMMANDER_CORE_XT_CMD_CLOSE_ENDPOINT        {0x05, 0x01, 0x01}
#define CORSAIR_COMMANDER_CORE_XT_CMD_OPEN_COLOR_ENDPOINT   {0x0D, 0x00}
#define CORSAIR_COMMANDER_CORE_XT_CMD_CLOSE_COLOR_ENDPOINT  {0x05, 0x01}
#define CORSAIR_COMMANDER_CORE_XT_CMD_READ                  {0x08, 0x01}
#define CORSAIR_COMMANDER_CORE_XT_CMD_WRITE                 {0x09, 0x01}
#define CORSAIR_COMMANDER_CORE_XT_CMD_WRITE_DATA            {0x06, 0x01}
#define CORSAIR_COMMANDER_CORE_XT_CMD_FLUSH                 {0x15, 0x01}

/*-----------------------------------------------------*\
| Mode codes                                            |
\*-----------------------------------------------------*/
#define CORSAIR_COMMANDER_CORE_XT_MODE_SET_COLOR            {0x22}
#define CORSAIR_COMMANDER_CORE_XT_MODE_WRITE_CONFIG         {0x1E, 0x00}
#define CORSAIR_COMMANDER_CORE_XT_MODE_WRITE_LED_CONFIG     {0x1D, 0x00}

/*-----------------------------------------------------*\
| Data types                                            |
\*-----------------------------------------------------*/
#define CORSAIR_COMMANDER_CORE_XT_DATA_TYPE_RGB_PORT        {0x20}
#define CORSAIR_COMMANDER_CORE_XT_DATA_TYPE_SET_COLOR       {0x12, 0x00}
#define CORSAIR_COMMANDER_CORE_XT_DATA_TYPE_PORT_STATE      {0x0D, 0x00}
#define CORSAIR_COMMANDER_CORE_XT_DATA_TYPE_LED_AMOUNT      {0x0C, 0x00}


/*-----------------------------------------------------*\
| Port status                                           |
\*-----------------------------------------------------*/
#define CORSAIR_COMMANDER_CORE_XT_ENABLE_PORT               {0x01}
#define CORSAIR_COMMANDER_CORE_XT_DISABLE_PORT              {0x00}

struct LedDevice
{
    std::string     display_name    = "Unknown";
    unsigned char   led_channels    = 0;
    unsigned char   device_command  = 0;
    bool            hub_device      = false;
    bool            hub_fan         = false;
};

class CorsairCommanderCoreXTController
{
public:
    CorsairCommanderCoreXTController(hid_device* dev_handle, const char* dev_path, std::string dev_name, wchar_t* dev_serial);
    ~CorsairCommanderCoreXTController();

    std::string                             GetFirmwareString();
    std::string                             GetNameString();
    std::string                             GetLocationString();
    std::string                             GetSerialString();
    std::vector<LedDevice>                  GetDevices();

    void                                    UpdateLights(RGBColor* colors, std::size_t num_colors);
    void                                    Keepalive();
private:
    hid_device*                             dev;
    std::string                             name;
    std::string                             location;
    std::string                             serial;
    std::vector<unsigned short>             version;
    std::vector<LedDevice>                  devices;

    DeviceGuardManager*                     guard_manager_ptr;

    void                                    GetControllerFirmware();
    void                                    GetControllerDevices();
    void                                    SetControllerSoftwareMode();
    void                                    SetControllerHardwareMode();
    void                                    InitializePhysicalPorts();
    void                                    ActivatePhysicalPorts();

    std::vector<unsigned char>              Read(std::vector<unsigned char> data_type);
    void                                    Write(std::vector<unsigned char> endpoint, std::vector<unsigned char> data_type, std::vector<unsigned char> data);
    void                                    WriteColor(unsigned char* data_type, unsigned char data_type_size, unsigned char* data, std::size_t data_size);
    std::vector<unsigned char>              Transfer(std::vector<unsigned char> command, std::vector<unsigned char> data, bool dev_timeout = false);
    std::vector<std::vector<unsigned char>> ProcessRgbPacketData(const std::vector<unsigned char>& data, unsigned short max_chunk_size);
    json                                    external_hub;
};
