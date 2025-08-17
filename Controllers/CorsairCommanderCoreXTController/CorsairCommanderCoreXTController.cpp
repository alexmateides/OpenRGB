/*---------------------------------------------------------*\
| CorsairCommanderCoreXTController.cpp                      |
|                                                           |
|   Driver for Corsair Commander Core XT                    |
|                                                           |
|   Nikola Jurkovic (jurkovic.nikola)           15 Aug 2025 |
|                                                           |
|   This file is part of the OpenRGB project                |
|   SPDX-License-Identifier: GPL-2.0-only                   |
\*---------------------------------------------------------*/

#include <cstring>
#include <LogManager.h>
#include "StringUtils.h"

#include "CorsairDeviceGuard.h"
#include "CorsairCommanderCoreXTController.h"

using namespace std::chrono_literals;

CorsairCommanderCoreXTController::CorsairCommanderCoreXTController(hid_device* dev_handle, const char* dev_path, std::string dev_name, wchar_t* dev_serial)
{
    dev                 = dev_handle;
    location            = dev_path;
    name                = dev_name;
    serial              = StringUtils::wstring_to_string(dev_serial);
    external_hub        = ResourceManager::get()->GetSettingsManager()->GetSettings("CorsairExternalHub");

    guard_manager_ptr   = new DeviceGuardManager(new CorsairDeviceGuard());

    /*-----------------------------------------------------*\
    | Get the firmware version                              |
    \*-----------------------------------------------------*/
    GetControllerFirmware();

    /*-----------------------------------------------------*\
    | Software Mode                                         |
    \*-----------------------------------------------------*/
    SetControllerSoftwareMode();

    /*-----------------------------------------------------*\
    | Initialize ports                                      |
    \*-----------------------------------------------------*/
    InitializePhysicalPorts();

    /*-----------------------------------------------------*\
    | Get connected devices                                 |
    \*-----------------------------------------------------*/
    GetControllerDevices();

    /*-----------------------------------------------------*\
    | Activate and configure ports                          |
    \*-----------------------------------------------------*/
    ActivatePhysicalPorts();

    /*-----------------------------------------------------*\
    | Open color endpoint                                   |
    \*-----------------------------------------------------*/
    Transfer(CORSAIR_COMMANDER_CORE_XT_CMD_OPEN_COLOR_ENDPOINT, CORSAIR_COMMANDER_CORE_XT_MODE_SET_COLOR);
}

CorsairCommanderCoreXTController::~CorsairCommanderCoreXTController()
{
    /*-----------------------------------------------------*\
    | Close color endpoint                                  |
    \*-----------------------------------------------------*/
    Transfer(CORSAIR_COMMANDER_CORE_XT_CMD_CLOSE_COLOR_ENDPOINT, { });

    /*-----------------------------------------------------*\
    | Hardware Mode                                         |
    \*-----------------------------------------------------*/
    SetControllerHardwareMode();

    hid_close(dev);
    delete guard_manager_ptr;
}


std::string CorsairCommanderCoreXTController::GetFirmwareString()
{
    char buffer[20];
    std::snprintf(buffer, sizeof(buffer), "v%d.%d.%d", version[0], version[1], version[2]);
    return std::string(buffer);
}

std::string CorsairCommanderCoreXTController::GetNameString()
{
    return(name);
}

std::string CorsairCommanderCoreXTController::GetLocationString()
{
    return("HID: " + location);
}

std::string CorsairCommanderCoreXTController::GetSerialString()
{
    return(serial);
}

std::vector<LedDevice> CorsairCommanderCoreXTController::GetDevices()
{
    return(devices);
}

void CorsairCommanderCoreXTController::UpdateLights(RGBColor* colors, std::size_t num_colors)
{
    /*-----------------------------------------------------*\
    | Send color buffer, R,G,B                              |
    \*-----------------------------------------------------*/
    std::vector<unsigned char> color_data;
    color_data.resize(num_colors * 3);

    unsigned char* ptr = color_data.data();
    for(std::size_t i = 0; i < num_colors; i++)
    {
        *ptr++ = RGBGetRValue(colors[i]);
        *ptr++ = RGBGetGValue(colors[i]);
        *ptr++ = RGBGetBValue(colors[i]);
    }

    WriteColor(CORSAIR_COMMANDER_CORE_XT_DATA_TYPE_SET_COLOR, color_data);
}

void CorsairCommanderCoreXTController::Keepalive()
{
    Transfer(CORSAIR_COMMANDER_CORE_XT_CMD_FIRMWARE, { });
}

void CorsairCommanderCoreXTController::GetControllerFirmware()
{
    /*-----------------------------------------------------*\
    | Get the firmware version                              |
    \*-----------------------------------------------------*/
    std::vector<unsigned char> firmware_data    = Transfer(CORSAIR_COMMANDER_CORE_XT_CMD_FIRMWARE, { });
    version =
    {
        firmware_data[3],
        firmware_data[4],
        static_cast<unsigned short>(firmware_data[5] | (firmware_data[7] << 8))
    };
}

void CorsairCommanderCoreXTController::GetControllerDevices()
{
    devices.clear();

    /*-----------------------------------------------------------------------------------------------------------------------------*\
    | The hub is processed first, as when enabled, the RGB packet is the first item in the array, preceding the internal RGB ports. |
    \*-----------------------------------------------------------------------------------------------------------------------------*/
    if(external_hub["devices"].size() > 0)
    {
        unsigned char device_idx = 0;

        if(external_hub["devices"][device_idx].contains("device_amount") &&
            external_hub["devices"][device_idx].contains("device_command") &&
            external_hub["devices"][device_idx].contains("device_led_channels") &&
            external_hub["devices"][device_idx].contains("device_display_name"))
        {
            unsigned char device_amount         = external_hub["devices"][device_idx]["device_amount"].get<unsigned char>();
            unsigned char device_command        = external_hub["devices"][device_idx]["device_command"].get<unsigned char>();
            unsigned char device_led_channels   = external_hub["devices"][device_idx]["device_led_channels"].get<unsigned char>();
            std::string device_display_name     = external_hub["devices"][device_idx]["device_display_name"];
            bool device_is_fan                  = external_hub["devices"][device_idx]["device_is_fan"].get<bool>();

            for(int i = 0; i < device_amount; i++)
            {
                LedDevice device                = { device_display_name, device_led_channels, device_command, true, device_is_fan };
                devices.push_back(device);
            }
        }
    }

    std::vector<unsigned char> buffer = Read(CORSAIR_COMMANDER_CORE_XT_DATA_TYPE_RGB_PORT);

    /*---------------------------------------------------------------------*\
    | Channel data starts from position 10 and 4x increments per channel    |
    \*---------------------------------------------------------------------*/
    const unsigned char* led_data = buffer.data() + 10;

    for(int i = 0; i < CORSAIR_COMMANDER_CORE_XT_PORT_COUNT; i++)
    {
        LOG_INFO("[CorsairCommanderCoreXTController] Probing port %d", i);

        int port_status         = led_data[i * 4] | (led_data[i * 4 + 1] << 8);
        bool port_connected     = (port_status == 2);

        LedDevice device{};

        if(port_connected)
        {
            int port_led_amount = led_data[i * 4 + 2] | (led_data[i * 4 + 3] << 8);
            if(port_led_amount > 0)
            {
                LOG_INFO("[CorsairCommanderCoreXTController] Found active port %d with LED amount of %d", i, port_led_amount);

                const char* device_name         = nullptr;
                device.led_channels             = static_cast<unsigned char>(port_led_amount);
                unsigned char device_command    = 0;

                switch(port_led_amount)
                {
                    case 4:
                        device_name             = "ML PRO RGB Series Fan";
                        device_command          = 3;
                        break;
                    case 8:
                        device_name             = "8-LED Series Fan";
                        device_command          = 5;
                        break;
                    case 10:
                        device_name             = "RGB Led Strip";
                        device_command          = 1;
                        break;
                    case 12:
                        device_name             = "HD RGB Series Fan";
                        device_command          = 4;
                        break;
                    case 16:
                        device_name             = "LL RGB Series Fan";
                        device_command          = 2;
                        break;
                    case 34:
                        device_name             = "QL RGB Series Fan";
                        device_command          = 6;
                        break;
                    default:
                        device_name             = "Unknown RGB Device";
                        device_command          = 0;
                        break;
                }

                device.display_name             = device_name;
                device.device_command           = device_command;
            }
            else
            {
                LOG_WARNING("[CorsairCommanderCoreXTController] Found active port %d without LED amount", i);
            }
        }
        else
        {
            LOG_INFO("[CorsairCommanderCoreXTController] Port %d is disconnected", i);
        }
        devices.push_back(device);
    }
}

void CorsairCommanderCoreXTController::SetControllerSoftwareMode()
{
    Transfer(CORSAIR_COMMANDER_CORE_XT_CMD_SOFTWARE_MODE, { });
}

void CorsairCommanderCoreXTController::SetControllerHardwareMode()
{
    Transfer(CORSAIR_COMMANDER_CORE_XT_CMD_HARDWARE_MODE, { });
}

void CorsairCommanderCoreXTController::InitializePhysicalPorts()
{
    for(int i = 1; i <= CORSAIR_COMMANDER_CORE_XT_PORT_COUNT; i++)
    {
        LOG_INFO("[CorsairCommanderCoreXTController] Performing port %d initialization", i);

        std::vector<uint8_t> initialize_port = { 0x14, static_cast<uint8_t>(i), 0x01 };
        Transfer(initialize_port, { });
    }

    /*-----------------------------------------------------*\
    | Wait for 500ms for initialization to finish           |
    \*-----------------------------------------------------*/
    std::this_thread::sleep_for(std::chrono::milliseconds(CORSAIR_COMMANDER_CORE_XT_SLEEP_TIME_MS));
}

void CorsairCommanderCoreXTController::ActivatePhysicalPorts()
{
    unsigned char led_channels  = 0;

    std::vector<unsigned char> buffer;
    buffer.push_back(CORSAIR_COMMANDER_CORE_XT_PORT_COUNT + 1);

    if(external_hub["devices"].size() > 0)
    {
        unsigned char device_idx = 0;

        if(external_hub["devices"][device_idx].contains("device_amount"))
        {
            /*---------------------------------------------------------------------*\
            | Hub activation is performed based on the number of devices configured |
            \*---------------------------------------------------------------------*/
            unsigned char device_command    = external_hub["devices"][device_idx]["device_command"].get<unsigned char>();
            bool device_is_fan              = external_hub["devices"][device_idx]["device_is_fan"].get<bool>();
            if(device_is_fan)
            {
                /*-----------------------------------------------------*\
                | Fan device require amount                             |
                \*-----------------------------------------------------*/
                unsigned char device_amount = external_hub["devices"][device_idx]["device_amount"].get<unsigned char>();
                buffer.push_back(device_amount);
            }
            else
            {
                /*-----------------------------------------------------*\
                | Everything else is just 0x01, 0x01                    |
                \*-----------------------------------------------------*/
                buffer.push_back(CORSAIR_COMMANDER_CORE_XT_ENABLE_PORT);
                buffer.push_back(device_command);
            }
        }
        else
        {
            buffer.push_back(CORSAIR_COMMANDER_CORE_XT_DISABLE_PORT);
        }
    }
    else
    {
        buffer.push_back(CORSAIR_COMMANDER_CORE_XT_DISABLE_PORT);
    }

    for(std::size_t zone_idx = 0; zone_idx < devices.size(); zone_idx++)
    {
        LedDevice device = devices[zone_idx];
        if(device.led_channels > 0)
        {
            /*-----------------------------------------------------*\
            | Hub external port                                     |
            \*-----------------------------------------------------*/
            if(device.hub_device)
            {
                if(device.hub_fan)
                {
                    /*---------------------------------------------------------*\
                    | Hub fan device uses single port indetification at start   |
                    \*---------------------------------------------------------*/
                    buffer.push_back(device.device_command);
                }
                else
                {
                    /*-------------------------------------------------------------------------------------*\
                    | Non-fan devices are not appended to the buffer. We only count amount of LED channels  |
                    \*-------------------------------------------------------------------------------------*/
                    led_channels += device.led_channels;
                }
            }
            else
            {
                /*-----------------------------------------------------*\
                | Hub internal ports                                    |
                \*-----------------------------------------------------*/
                buffer.push_back(CORSAIR_COMMANDER_CORE_XT_ENABLE_PORT);
                buffer.push_back(device.device_command);
            }
        }
        else
        {
            /*-----------------------------------------------------*\
            | Port is disabled                                      |
            \*-----------------------------------------------------*/
            buffer.push_back(CORSAIR_COMMANDER_CORE_XT_DISABLE_PORT);
        }
    }

    /*-----------------------------------------------------*\
    | Write config data to the device                       |
    \*-----------------------------------------------------*/
    Write(
        CORSAIR_COMMANDER_CORE_XT_MODE_WRITE_CONFIG,
        CORSAIR_COMMANDER_CORE_XT_DATA_TYPE_PORT_STATE,
        buffer
    );

    /*-----------------------------------------------------*\
    | If we have non-fan devices, write proper LED amount   |
    \*-----------------------------------------------------*/
    if(led_channels > 0)
    {
        buffer.clear();

        /*-----------------------------------------------------*\
        | 2 for LED data, 13 are empty                          |
        \*-----------------------------------------------------*/
        buffer.push_back(CORSAIR_COMMANDER_CORE_XT_PORT_COUNT + 1);
        buffer.push_back(led_channels);
        for(int i = 0; i < 13; i++)
        {
            buffer.push_back(0);
        }

        Write(
            CORSAIR_COMMANDER_CORE_XT_MODE_WRITE_LED_CONFIG,
            CORSAIR_COMMANDER_CORE_XT_DATA_TYPE_LED_AMOUNT,
            buffer
        );
    }

    /*-----------------------------------------------------*\
    | Wait for 500ms for activation to finish               |
    \*-----------------------------------------------------*/
    std::this_thread::sleep_for(std::chrono::milliseconds(CORSAIR_COMMANDER_CORE_XT_SLEEP_TIME_MS));
}

std::vector<unsigned char> CorsairCommanderCoreXTController::Read(std::vector<unsigned char> data_type)
{
    DeviceGuardLock lock = guard_manager_ptr->AwaitExclusiveAccess();

    /*-----------------------------------------------------*\
    | Close existing endpoint                               |
    \*-----------------------------------------------------*/
    Transfer(CORSAIR_COMMANDER_CORE_XT_CMD_CLOSE_ENDPOINT, data_type);

    /*-----------------------------------------------------*\
    | Open endpoint                                         |
    \*-----------------------------------------------------*/
    Transfer(CORSAIR_COMMANDER_CORE_XT_CMD_OPEN_ENDPOINT, data_type);

    /*-----------------------------------------------------*\
    | Read data from device                                 |
    \*-----------------------------------------------------*/
    std::vector<unsigned char> buffer = Transfer(CORSAIR_COMMANDER_CORE_XT_CMD_READ, data_type);

    /*-----------------------------------------------------*\
    | Close existing endpoint                               |
    \*-----------------------------------------------------*/
    Transfer(CORSAIR_COMMANDER_CORE_XT_CMD_CLOSE_ENDPOINT, data_type);

    return buffer;
}

void CorsairCommanderCoreXTController::Write(std::vector<unsigned char> endpoint, std::vector<unsigned char> data_type, std::vector<unsigned char> data)
{
    DeviceGuardLock lock = guard_manager_ptr->AwaitExclusiveAccess();

    std::vector<unsigned char> buffer
    (
        data_type.size() + data.size() + (CORSAIR_COMMANDER_CORE_XT_PACKET_HEADER + 2)
    );

    /*-----------------------------------------------------*\
    | Write data length in little-endian                    |
    \*-----------------------------------------------------*/
    unsigned short data_len = static_cast<unsigned short>(data.size() + 2);
    buffer[0] = static_cast<unsigned char>(data_len & 0xFF);
    buffer[1] = static_cast<unsigned char>((data_len >> 8) & 0xFF);

    /*-----------------------------------------------------*\
    | Empty                                                 |
    \*-----------------------------------------------------*/
    buffer[2] = 0;
    buffer[3] = 0;

    /*-----------------------------------------------------*\
    | data_type                                             |
    \*-----------------------------------------------------*/
    memcpy(
        buffer.data() + (CORSAIR_COMMANDER_CORE_XT_PACKET_HEADER + 2),
        data_type.data(),
        data_type.size()
    );

    /*-----------------------------------------------------*\
    | data                                                  |
    \*-----------------------------------------------------*/
    memcpy(
        buffer.data() + (CORSAIR_COMMANDER_CORE_XT_PACKET_HEADER + 2) + data_type.size(),
        data.data(),
        data.size()
    );

    /*-----------------------------------------------------*\
    | Close existing endpoint                               |
    \*-----------------------------------------------------*/
    Transfer(CORSAIR_COMMANDER_CORE_XT_CMD_CLOSE_ENDPOINT, endpoint);

    /*-----------------------------------------------------*\
    | Open endpoint                                         |
    \*-----------------------------------------------------*/
    Transfer(CORSAIR_COMMANDER_CORE_XT_CMD_OPEN_ENDPOINT, endpoint);

    /*-----------------------------------------------------*\
    | Prepare for write                                     |
    \*-----------------------------------------------------*/
    Transfer(CORSAIR_COMMANDER_CORE_XT_CMD_WRITE, { });

    /*-----------------------------------------------------*\
    | Write data                                            |
    \*-----------------------------------------------------*/
    Transfer(CORSAIR_COMMANDER_CORE_XT_CMD_WRITE_DATA, buffer);

    /*-----------------------------------------------------*\
    | Close existing endpoint                               |
    \*-----------------------------------------------------*/
    Transfer(CORSAIR_COMMANDER_CORE_XT_CMD_CLOSE_ENDPOINT, endpoint);

    /*-----------------------------------------------------*\
    | Flush                                                 |
    \*-----------------------------------------------------*/
    Transfer(CORSAIR_COMMANDER_CORE_XT_CMD_FLUSH, { });
}

void CorsairCommanderCoreXTController::WriteColor(std::vector<unsigned char> data_type, std::vector<unsigned char> data)
{
    DeviceGuardLock lock = guard_manager_ptr->AwaitExclusiveAccess();

    std::vector<unsigned char> buffer
    (
        data_type.size() + data.size() + (CORSAIR_COMMANDER_CORE_XT_PACKET_HEADER + 2)
    );

    /*-----------------------------------------------------*\
    | Write data length in little-endian                    |
    \*-----------------------------------------------------*/
    unsigned short data_len = static_cast<unsigned short>(data.size() + 2);
    buffer[0] = static_cast<unsigned char>(data_len & 0xFF);
    buffer[1] = static_cast<unsigned char>((data_len >> 8) & 0xFF);

    /*-----------------------------------------------------*\
    | Empty                                                 |
    \*-----------------------------------------------------*/
    buffer[2] = 0;
    buffer[3] = 0;

    /*-----------------------------------------------------*\
    | data_type                                             |
    \*-----------------------------------------------------*/
    memcpy(
        buffer.data() + (CORSAIR_COMMANDER_CORE_XT_PACKET_HEADER + 2),
        data_type.data(),
        data_type.size()
    );

    /*-----------------------------------------------------*\
    | data                                                  |
    \*-----------------------------------------------------*/
    memcpy(
        buffer.data() + (CORSAIR_COMMANDER_CORE_XT_PACKET_HEADER + 2) + data_type.size(),
        data.data(),
        data.size()
    );

    std::vector<std::vector<unsigned char>> chunks = ProcessRgbPacketData(buffer, CORSAIR_COMMANDER_CORE_XT_MAX_SIZE_PER_PACKET);

    for(size_t i = 0; i < chunks.size(); i++)
    {
        if(i == 0)
        {
            /*-----------------------------------------------------*\
            | Initial color packet                                  |
            \*-----------------------------------------------------*/
            Transfer(CORSAIR_COMMANDER_CORE_XT_CMD_WRITE_COLOR, chunks[i]);
        }
        else
        {
            /*-----------------------------------------------------*\
            | Everything else follows 0x07, 0x00                    |
            \*-----------------------------------------------------*/
            Transfer(CORSAIR_COMMANDER_CORE_XT_CMD_WRITE_COLOR_NEXT, chunks[i]);
        }
    }
}

std::vector<unsigned char> CorsairCommanderCoreXTController::Transfer(std::vector<unsigned char> command, std::vector<unsigned char> data, bool dev_timeout)
{
    DeviceGuardLock lock = guard_manager_ptr->AwaitExclusiveAccess();

    std::vector<unsigned char> buffer(CORSAIR_COMMANDER_CORE_XT_PACKET_SIZE, 0x00);

    buffer[1] = 0x08;

    memcpy(
        buffer.data() + CORSAIR_COMMANDER_CORE_XT_PACKET_HEADER,
        command.data(),
        command.size()
    );

    if(!data.empty())
    {
        memcpy(
            buffer.data() + CORSAIR_COMMANDER_CORE_XT_PACKET_HEADER + command.size(),
            data.data(),
            data.size()
        );
    }

    hid_write(dev, buffer.data(), CORSAIR_COMMANDER_CORE_XT_PACKET_SIZE);

    int read_size;

    if(dev_timeout)
    {
        read_size = hid_read_timeout(
            dev,
            buffer.data(),
            CORSAIR_COMMANDER_CORE_XT_PACKET_SIZE - 1,
            CORSAIR_COMMANDER_CORE_XT_SLEEP_TIME_MS
        );
    }
    else
    {
        read_size = hid_read(dev, buffer.data(), CORSAIR_COMMANDER_CORE_XT_PACKET_SIZE - 1);
    }

    if(read_size > 0)
    {
        buffer.resize(read_size);
    }
    else
    {
        buffer.clear();
    }

    return buffer;
}

std::vector<std::vector<unsigned char>> CorsairCommanderCoreXTController::ProcessRgbPacketData(const std::vector<unsigned char>& data, size_t max_chunk_size)
{
    std::vector<std::vector<unsigned char>> buffer;
    size_t offset = 0;

    while(offset < data.size())
    {
        size_t chunk_size = std::min(max_chunk_size, data.size() - offset);
        buffer.emplace_back(data.begin() + offset, data.begin() + offset + chunk_size);
        offset += chunk_size;
    }

    return buffer;
}
