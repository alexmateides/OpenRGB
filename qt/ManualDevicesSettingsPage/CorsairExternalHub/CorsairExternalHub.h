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
};
