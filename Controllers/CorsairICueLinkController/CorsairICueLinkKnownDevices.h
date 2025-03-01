/*---------------------------------------------------------*\
| CorsairICueLinkKnownDevices.cpp                           |
|                                                           |
|   Driver for Corsair iCue Link System Hub                 |
|                                                           |
|   Aiden Vigue (acvigue)                       2 Mar 2025  |
|                                                           |
|   This file is part of the OpenRGB project                 |
|   SPDX-License-Identifier: GPL-2.0-only                    |
\*---------------------------------------------------------*/

#pragma once

#include "CorsairICueLinkProtocol.h"

static const CorsairICueLinkDeviceType known_devices[] = {
    { 0x05, 0x02, "iCUE LINK 5000T RGB", 160 },
    { 0x05, 0x01, "iCUE LINK 9000D RGB AIRFLOW", 22 },
    { 0x05, 0x00, "iCUE LINK ADAPTER", 16 },
    { 0x06, 0x00, "iCUE LINK COOLER PUMP LCD", 24 },
    { 0x11, 0x00, "iCUE LINK TITAN 240", 20 },
    { 0x11, 0x04, "iCUE LINK TITAN 240", 20 },
    { 0x07, 0x00, "iCUE LINK H100i RGB", 20 },
    { 0x07, 0x04, "iCUE LINK H100i RGB", 20 },
    { 0x11, 0x01, "iCUE LINK TITAN 280", 20 },
    { 0x07, 0x01, "iCUE LINK H115i RGB", 20 },
    { 0x11, 0x02, "iCUE LINK TITAN 360", 20 },
    { 0x11, 0x05, "iCUE LINK TITAN 360", 20 },
    { 0x07, 0x02, "iCUE LINK H150i RGB", 20 },
    { 0x07, 0x05, "iCUE LINK H150i RGB", 20 },
    { 0x11, 0x03, "iCUE LINK TITAN 420", 20 },
    { 0x07, 0x03, "iCUE LINK H170i RGB", 20 },
    { 0x10, 0x00, "VRM COOLER MODULE", 0 },
    { 0x02, 0x00, "iCUE LINK LX RGB", 18 },
    { 0x14, 0x00, "ORIGIN OA", 0 },
    { 0x01, 0x00, "iCUE LINK QX RGB", 34 },
    { 0x13, 0x00, "iCUE LINK RX", 0 },
    { 0x04, 0x00, "iCUE LINK RX MAX", 0 },
    { 0x0F, 0x00, "iCUE LINK RX RGB", 8 },
    { 0x03, 0x00, "iCUE LINK RX RGB MAX", 8 },
    { 0x09, 0x00, "iCUE LINK XC7 ELITE", 0 },
    { 0x0C, 0x00, "iCUE LINK XD5 ELITE", 22 },
    { 0x0E, 0x00, "iCUE LINK XD5 ELITE LCD", 22 },
    { 0x0A, 0x00, "iCUE LINK XG3 HYBRID", 0 },
    { 0x0D, 0x00, "iCUE LINK XG7 RGB", 16 }
};

CorsairICueLinkDeviceType* FindCorsairICueLinkDeviceType(unsigned char type, unsigned char model)
{
    for (size_t i = 0; i < sizeof(known_devices) / sizeof(known_devices[0]); i++)
    {
        if (known_devices[i].type == type && known_devices[i].model == model)
        {
            return (CorsairICueLinkDeviceType*)&known_devices[i];
        }
    }

    return nullptr;
}
