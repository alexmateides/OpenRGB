/*---------------------------------------------------------*\
| CorsairICueLinkHub.h                                      |
|                                                           |
|   Driver for Corsair iCue Link System Hub                 |
|                                                           |
|   Aiden Vigue (acvigue)                       2 Mar 2025  |
|                                                           |
|   This file is part of the OpenRGB project                 |
|   SPDX-License-Identifier: GPL-2.0-only                    |
\*---------------------------------------------------------*/

#pragma once

#include <chrono>
#include <vector>
#include <hidapi.h>

#include "RGBController_CorsairICueLinkEndpoint.h"
#include "CorsairICueLinkProtocol.h"
#include "DeviceGuardManager.h"

class CorsairICueLinkHub
{
public:
    CorsairICueLinkHub(hid_device* dev_handle, const char* path, int pid);
    ~CorsairICueLinkHub();

    std::string    GetFirmwareString();
    std::string    GetLocationString();

    void           KeepaliveThread();
    void           UpdateLights();
    void           EndpointTearDown(RGBController_CorsairICueLinkEndpoint* endpoint);

private:
    hid_device* dev;
    std::thread* keepalive_thread;
    std::atomic<bool>                                   keepalive_thread_run;
    std::atomic<bool>                                   controller_ready;
    std::string                                         location;
    std::vector<RGBController_CorsairICueLinkEndpoint*> endpoints;
    unsigned short int                                  version[3] = { 0, 0, 0 };
    int                                                 pid;
    std::chrono::time_point<std::chrono::steady_clock>  last_commit_time;
    DeviceGuardManager* guard_manager_ptr;

    void        InitHub();
    void        GetEndpoints();

    std::vector<std::vector<unsigned char>> ProcessMultiChunkPacket(const std::vector<unsigned char>& data, size_t max_chunk_size);
    std::vector<unsigned char>              SendCommand(std::vector<unsigned char> command, std::vector<unsigned char> data,
        std::vector<unsigned char> waitForDataType);

    std::vector<unsigned char>              Read(std::vector<unsigned char> endpoint, std::vector<unsigned char> data_type);
    void                                    Write(std::vector<unsigned char> endpoint, std::vector<unsigned char> data_type,
        std::vector<unsigned char> data, CORSAIR_ICUE_ENDPOINT_TYPE endpoint_type);

};
