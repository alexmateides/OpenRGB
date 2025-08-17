/*---------------------------------------------------------*\
| CorsairExternalHub.h                                      |
|                                                           |
|   User interface for 6 port Corsair external RGB Hub      |
|                                                           |
|   Nikola Jurkovic (jurkovic.nikola)           16 Aug 2025 |
|                                                           |
|   This file is part of the OpenRGB project                |
|   SPDX-License-Identifier: GPL-2.0-only                   |
\*---------------------------------------------------------*/

#pragma once

#include "BaseManualDeviceEntry.h"

namespace Ui
{
    class CorsairExternalHub;
}

#define DEVICE_NAME_MAX_LENGTH  64
#define HUB_MAX_AMOUNT          9

struct device_definition
{
    unsigned char device_index;
    unsigned char device_command;
    unsigned char device_led_channels;
    unsigned char device_max_amount;
    bool device_is_fan = false;
};

struct hub_device
{
    char device_name[DEVICE_NAME_MAX_LENGTH];
    device_definition values;
};

/*-----------------------------------------------------*\
| Device name, <device command, led channels, type>     |
\*-----------------------------------------------------*/
const hub_device hub_devices[] =
{
    {
        "ML PRO RGB Series Fan",
        {0, 3, 4, 6, true}
    },
    {
        "8-LED Series Fan",
        {1, 5, 8, 6, true}
    },
    {
        "HD RGB Series Fan",
        {2, 4, 12, 6, true}
    },
    {
        "LL RGB Series Fan",
        {3, 2, 16, 6, true}
    },
    {
        "QL RGB Series Fan",
        {4, 6, 34, 6, true}
    },
    {
        "RGB Led Strip",
        {5, 1, 10, 6}
    },
    {
        "ARGB PSU Cable Strip",
        {6, 1, 25, 1}
    },
    {
        "LC100 Accent Triangles",
        {7, 1, 9, 9}
    },
    {
        "XC7 / XC9 CPU Block",
        {8, 1, 16, 1}
    },
    {
        "XC5 (PRO) / XC8 (PRO) CPU Block",
        {9, 1, 8, 1}
    },
    {
        "XD5 Pump / Res Combo",
        {10, 1, 10, 2}
    },
    {
        "GPU Block",
        {11, 1, 16, 2}
    },
    {
        "XD3 Pump / Res Combo",
        {12, 1, 16, 2}
    },
    {
        "XD7 Pump / Res Combo",
        {13, 1, 34, 1}
    },
    {
        "LS Aurora 350mm",
        {14, 1, 40, 5}
    },
    {
        "LS Aurora 430mm",
        {15, 1, 49, 4}
    }
};

#define HUB_DEVICE_COUNT ((int)(sizeof(hub_devices) / sizeof(hub_devices[0])))

Q_DECLARE_METATYPE(device_definition)

class CorsairExternalHub : public BaseManualDeviceEntry
{
    Q_OBJECT

public:
    explicit CorsairExternalHub(QWidget *parent = nullptr);
    ~CorsairExternalHub();
    void loadFromSettings(const json& data);
    json saveSettings() override;
    bool isDataValid() override;

private:
    Ui::CorsairExternalHub *ui;

private slots:
    void changeEvent(QEvent *event) override;
    void onDeviceComboBoxChanged(int index);
};
