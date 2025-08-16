/*---------------------------------------------------------*\
| RGBController_CorsairCommanderCoreXT.h                    |
|                                                           |
|   RGBController for Corsair Commander Core XT             |
|                                                           |
|   Nikola Jurkovic (jurkovic.nikola)           15 Aug 2025 |
|                                                           |
|   This file is part of the OpenRGB project                |
|   SPDX-License-Identifier: GPL-2.0-only                   |
\*---------------------------------------------------------*/

#pragma once

#include <atomic>
#include <chrono>
#include <thread>
#include "CorsairCommanderCoreXTController.h"
#include "RGBController.h"

class RGBController_CorsairCommanderCoreXT : public RGBController
{
public:
    RGBController_CorsairCommanderCoreXT(CorsairCommanderCoreXTController* controller);
    ~RGBController_CorsairCommanderCoreXT();

    void SetupZones();

    void ResizeZone(int zone, int new_size);
    void DeviceUpdateLEDs();
    void UpdateZoneLEDs(int zone);
    void UpdateSingleLED(int led);

    void DeviceUpdateMode();

private:
    CorsairCommanderCoreXTController*                   controller;
    std::thread*                                        keepalive_thread;
    std::atomic<bool>                                   keepalive_thread_run;
    std::chrono::time_point<std::chrono::steady_clock>  last_update_time;

    void KeepaliveThread();
};
