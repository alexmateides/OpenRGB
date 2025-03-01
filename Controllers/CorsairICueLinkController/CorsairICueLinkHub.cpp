/*---------------------------------------------------------*\
| CorsairICueLinkHub.cpp                                    |
|                                                           |
|   Driver for Corsair iCue Link System Hub                 |
|                                                           |
|   Aiden Vigue (acvigue)                       2 Mar 2025  |
|                                                           |
|   This file is part of the OpenRGB project                 |
|   SPDX-License-Identifier: GPL-2.0-only                    |
\*---------------------------------------------------------*/

#include <cstring>
#include <LogManager.h>
#include <ResourceManager.h>

#include "CorsairDeviceGuard.h"
#include "CorsairICueLinkHub.h"
#include "CorsairICueLinkKnownDevices.h"
#include "CorsairICueLinkProtocol.h"
#include "RGBController_CorsairICueLinkEndpoint.h"

using namespace std::chrono_literals;

CorsairICueLinkHub::CorsairICueLinkHub(hid_device* dev_handle, const char* path, int pid)
{
    dev = dev_handle;
    location = path;
    keepalive_thread_run = 1;
    controller_ready = 0;
    this->pid = pid;
    guard_manager_ptr = new DeviceGuardManager(new CorsairDeviceGuard());

    InitHub();
    keepalive_thread = new std::thread(&CorsairICueLinkHub::KeepaliveThread, this);
}

CorsairICueLinkHub::~CorsairICueLinkHub()
{
    for (RGBController_CorsairICueLinkEndpoint* endpoint : endpoints)
    {
        delete endpoint;
    }

    keepalive_thread_run = 0;
    keepalive_thread->join();
    delete keepalive_thread;

    hid_close(dev);
    delete guard_manager_ptr;
}

void CorsairICueLinkHub::InitHub()
{
    std::vector<unsigned char> res = SendCommand(CORSAIR_ICUE_LINK_CMD_GET_FIRMWARE, { }, { });
    version[0] = res[0];
    version[1] = res[1];
    version[2] = res[2];

    SendCommand(CORSAIR_ICUE_LINK_CMD_SOFTWARE_MODE, { }, { });

    GetEndpoints();

    controller_ready = 1;
}

std::string CorsairICueLinkHub::GetFirmwareString()
{
    return "v" + std::to_string(version[0]) + "." + std::to_string(version[1]) + "." + std::to_string(version[2]);
}

std::string CorsairICueLinkHub::GetLocationString()
{
    return("HID: " + location);
}

void CorsairICueLinkHub::KeepaliveThread()
{
    while (keepalive_thread_run.load())
    {
        if (controller_ready)
        {
            UpdateLights();
        }
        std::this_thread::sleep_for(5s);
    }
}

//MARK: Endpoint Management
void CorsairICueLinkHub::GetEndpoints()
{
    for (RGBController_CorsairICueLinkEndpoint* endpoint : endpoints)
    {
        delete endpoint;
    }

    endpoints.clear();

    std::vector<unsigned char> res = Read(CORSAIR_ICUE_LINK_MODE_GET_DEVICES, CORSAIR_ICUE_LINK_DATA_TYPE_GET_DEVICES);
    unsigned char channel = res[6];
    std::vector<unsigned char> index = std::vector<unsigned char>(res.begin() + 7, res.end());
    size_t pos = 0;

    for (size_t i = 1; i < channel + 1; i++)
    {
        size_t device_id_length = index[pos + 7];
        if (device_id_length == 0)
        {
            pos += 8;
            continue;
        }

        std::vector<unsigned char> endpoint_metadata = std::vector<unsigned char>(index.begin() + pos, index.begin() + pos + 8);
        std::vector<unsigned char> endpoint_id = std::vector<unsigned char>(index.begin() + pos + 8, index.begin() + pos + 8 + device_id_length);

        unsigned char type = endpoint_metadata[2];
        unsigned char model = endpoint_metadata[3];

        CorsairICueLinkDeviceType* device_type = FindCorsairICueLinkDeviceType(type, model);

        if (device_type == nullptr)
        {
            pos += 8 + device_id_length;
            LOG_WARNING("CorsairICueLinkHub: Unknown device type: 0x%02x, model: 0x%02x", type, model);
            continue;
        }

        if (device_type->led_channels == 0)
        {
            LOG_WARNING("CorsairICueLinkHub: Device type %s has 0 LEDs, please open issue", device_type->display_name.c_str());
            pos += 8 + device_id_length;
            continue;
        }

        std::string endpoint_id_str(endpoint_id.begin(), endpoint_id.end());

        std::function<void(RGBController_CorsairICueLinkEndpoint*)> destroy_func = std::bind(&CorsairICueLinkHub::EndpointTearDown, this, std::placeholders::_1);
        std::function<void()> update_func = std::bind(&CorsairICueLinkHub::UpdateLights, this);
        RGBController_CorsairICueLinkEndpoint* endpoint = new RGBController_CorsairICueLinkEndpoint(device_type, endpoint_id, device_type->display_name + " " + endpoint_id_str, destroy_func, update_func);
        endpoints.push_back(endpoint);

        pos += 8 + device_id_length;
    }

    for (RGBController_CorsairICueLinkEndpoint* endpoint : endpoints)
    {
        ResourceManager::get()->RegisterRGBController(endpoint);
    }
}

void CorsairICueLinkHub::EndpointTearDown(RGBController_CorsairICueLinkEndpoint* endpoint)
{
    ResourceManager::get()->UnregisterRGBController(endpoint);
    endpoints.erase(std::remove(endpoints.begin(), endpoints.end(), endpoint), endpoints.end());

    if (endpoints.size() == 0)
    {
        delete this;
    }
}

void CorsairICueLinkHub::UpdateLights() {
    if (controller_ready && ((std::chrono::steady_clock::now() - last_commit_time) > std::chrono::milliseconds(33)))
    {
        size_t channel_count = std::accumulate(endpoints.begin(), endpoints.end(), 0, [](size_t sum, RGBController_CorsairICueLinkEndpoint* endpoint) {
            return sum + endpoint->colors.size();
            });

        std::vector<RGBColor> color_buf(channel_count, 0);

        size_t pos = 0;
        for (RGBController_CorsairICueLinkEndpoint* endpoint : endpoints)
        {
            for (RGBColor color : endpoint->colors)
            {
                color_buf[pos++] = color;
            }
        }

        //send color buffer, packed RGBRGBRGB
        std::vector<unsigned char> color_data;
        for (size_t i = 0; i < color_buf.size(); i++)
        {
            color_data.push_back(RGBGetRValue(color_buf[i]));
            color_data.push_back(RGBGetGValue(color_buf[i]));
            color_data.push_back(RGBGetBValue(color_buf[i]));
        }

        Write(CORSAIR_ICUE_LINK_MODE_SET_COLOR, CORSAIR_ICUE_LINK_DATA_TYPE_SET_COLOR, color_data, CORSAIR_ICUE_ENDPOINT_TYPE_COLOR);
        last_commit_time = std::chrono::steady_clock::now();
    }
}

//MARK: Communications
std::vector<std::vector<unsigned char>> CorsairICueLinkHub::ProcessMultiChunkPacket(const std::vector<unsigned char>& data, size_t max_chunk_size)
{
    std::vector<std::vector<unsigned char>> result;
    size_t offset = 0;

    while (offset < data.size())
    {
        size_t end = min(max_chunk_size, data.size() - offset);
        std::vector<unsigned char> chunk(data.begin() + offset, data.begin() + offset + end);
        result.push_back(chunk);
        offset += end;
    }

    return result;
}

std::vector<unsigned char> CorsairICueLinkHub::SendCommand(std::vector<unsigned char> command, std::vector<unsigned char> data, std::vector<unsigned char> waitForDataType) {
    std::vector<unsigned char> write_buf(CORSAIR_ICUE_LINK_BUFFER_WRITE_LENGTH);
    write_buf[2] = 0x01;

    size_t command_size = command.size();
    size_t data_size = data.size();

    for (size_t i = 0; i < command_size; i++)
    {
        write_buf[3 + i] = command[i];
    }

    for (size_t i = 0; i < data_size; i++)
    {
        write_buf[3 + command_size + i] = data[i];
    }

    std::vector<unsigned char> read_buf(CORSAIR_ICUE_LINK_BUFFER_READ_LENGTH);

    hid_write(dev, write_buf.data(), CORSAIR_ICUE_LINK_BUFFER_WRITE_LENGTH);
    hid_read_timeout(dev, read_buf.data(), CORSAIR_ICUE_LINK_BUFFER_READ_LENGTH, 1000);

    if (waitForDataType.size() != 2)
    {
        return read_buf;
    }

    int tries = 0;
    while ((read_buf[4] != waitForDataType[0]) && tries < 5)
    {
        std::fill(read_buf.begin(), read_buf.end(), 0);  // Clear the buffer before reading again
        hid_read_timeout(dev, read_buf.data(), CORSAIR_ICUE_LINK_BUFFER_READ_LENGTH, 1000);
        tries++;
    }

    return read_buf;
}

std::vector<unsigned char> CorsairICueLinkHub::Read(std::vector<unsigned char> endpoint, std::vector<unsigned char> data_type)
{
    /*---------------------------------------------------------*\
    | Private function to read data from an endpoint            |
    \*---------------------------------------------------------*/

    DeviceGuardLock _ = guard_manager_ptr->AwaitExclusiveAccess();
    SendCommand(CORSAIR_ICUE_LINK_CMD_CLOSE_ENDPOINT, endpoint, { });
    SendCommand(CORSAIR_ICUE_LINK_CMD_OPEN_ENDPOINT, endpoint, { });
    std::vector<unsigned char> res = SendCommand(CORSAIR_ICUE_LINK_CMD_READ, { }, data_type);
    SendCommand(CORSAIR_ICUE_LINK_CMD_CLOSE_ENDPOINT, endpoint, { });
    return res;
}

void CorsairICueLinkHub::Write(std::vector<unsigned char> endpoint, std::vector<unsigned char> data_type, std::vector<unsigned char> data, CORSAIR_ICUE_ENDPOINT_TYPE endpoint_type)
{
    std::vector<unsigned char> buf(data_type.size() + data.size() + CORSAIR_ICUE_LINK_WRITE_HEADER_SIZE);

    unsigned short data_len = data.size() + 2;
    buf[0] = (unsigned char)data_len & 0xFF;
    buf[1] = (unsigned char)(data_len >> 8) & 0xFF;

    //pack data type into next bytes
    for (size_t i = 0; i < data_type.size(); i++)
    {
        buf[CORSAIR_ICUE_LINK_WRITE_HEADER_SIZE + i] = data_type[i];
    }

    //pack data into next bytes
    for (size_t i = 0; i < data.size(); i++)
    {
        buf[CORSAIR_ICUE_LINK_WRITE_HEADER_SIZE + data_type.size() + i] = data[i];
    }

    SendCommand(CORSAIR_ICUE_LINK_CMD_CLOSE_ENDPOINT, endpoint, { });

    if (endpoint_type == CORSAIR_ICUE_ENDPOINT_TYPE_DEFAULT)
    {
        SendCommand(CORSAIR_ICUE_LINK_CMD_OPEN_ENDPOINT, endpoint, { });
        SendCommand(CORSAIR_ICUE_LINK_CMD_WRITE, buf, { });
        SendCommand(CORSAIR_ICUE_LINK_CMD_CLOSE_ENDPOINT, endpoint, { });
        return;
    }

    SendCommand(CORSAIR_ICUE_LINK_CMD_OPEN_COLOR_ENDPOINT, endpoint, { });

    std::vector<unsigned char> write_color_ep = CORSAIR_ICUE_LINK_CMD_WRITE_COLOR;
    std::vector<std::vector<unsigned char>> chunks = ProcessMultiChunkPacket(buf, CORSAIR_ICUE_LINK_MAXIMUM_BUFFER_PER_REQUEST);

    for (size_t i = 0; i < chunks.size(); i++)
    {
        write_color_ep[0] = write_color_ep[0] + i;
        SendCommand(write_color_ep, chunks[i], {});
    }

    SendCommand(CORSAIR_ICUE_LINK_CMD_CLOSE_ENDPOINT, endpoint, { });
}
