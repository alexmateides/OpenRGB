/*---------------------------------------------------------*\
| YeelightController.h                                      |
|                                                           |
|   Driver for Yeelight                                     |
|                                                           |
|   Adam Honse (CalcProgrammer1)                18 Jan 2021 |
|                                                           |
|   This file is part of the OpenRGB project                |
|   SPDX-License-Identifier: GPL-2.0-only                   |
\*---------------------------------------------------------*/

#pragma once

#include <string>
#include <thread>
#include <vector>
#include "RGBController.h"
#include "net_port.h"

#define YEELIGHT_BRIGHTNESS_MAX   100
#define YEELIGHT_BRIGHTNESS_MIN   1

class YeelightController
{
public:
    YeelightController(std::string ip);
    ~YeelightController();

    std::string GetLocation();
    std::string GetName();
    std::string GetVersion();
    std::string GetManufacturer();
    std::string GetUniqueID();

    void StartUDPSession();
    void KeepAlive();
    void SetPower(bool power = true, int transition_time = 50);
    void SetBrightness(int brightness, int transition_time = 50);
    void SetColor(unsigned char red, unsigned char green, unsigned char blue);

private:
    std::string location;
    std::string token;
    std::chrono::steady_clock::time_point last_command_time;
    std::atomic<bool> session_active;
    net_port port;
    bool current_power_state;
    net_port music_mode_server;
    SOCKET *music_mode_sock;
};
