/*---------------------------------------------------------*\
| CorsairExternalHub.cpp                                    |
|                                                           |
|   User interface for 6 port Corsair external RGB Hub      |
|                                                           |
|   Nikola Jurkovic (jurkovic.nikola)           16 Aug 2025 |
|                                                           |
|   This file is part of the OpenRGB project                |
|   SPDX-License-Identifier: GPL-2.0-only                   |
\*---------------------------------------------------------*/

#include "CorsairExternalHub.h"
#include "ui_CorsairExternalHub.h"
#include "nlohmann/json.hpp"

using json = nlohmann::json;

CorsairExternalHub::CorsairExternalHub(QWidget *parent) :
    BaseManualDeviceEntry(parent),
    ui(new Ui::CorsairExternalHub)
{
    ui->setupUi(this);

    /*-----------------------------------------------------*\
    | Device name, <device command, led channels>           |
    \*-----------------------------------------------------*/
    ui->DeviceComboBox->addItem("ML PRO RGB Series Fan",    QVariant::fromValue(QPair<int,int>(3, 4)));
    ui->DeviceComboBox->addItem("8-LED Series Fan",         QVariant::fromValue(QPair<int,int>(5, 8)));
    ui->DeviceComboBox->addItem("RGB Led Strip",            QVariant::fromValue(QPair<int,int>(1, 10)));
    ui->DeviceComboBox->addItem("HD RGB Series Fan",        QVariant::fromValue(QPair<int,int>(4, 12)));
    ui->DeviceComboBox->addItem("LL RGB Series Fan",        QVariant::fromValue(QPair<int,int>(2, 16)));
    ui->DeviceComboBox->addItem("QL RGB Series Fan",        QVariant::fromValue(QPair<int,int>(6, 34)));

    /*-----------------------------------------------------*\
    | Hub can host up to 6 devices                          |
    \*-----------------------------------------------------*/
    ui->AmountComboBox->addItem("1", QVariant(1));
    ui->AmountComboBox->addItem("2", QVariant(2));
    ui->AmountComboBox->addItem("3", QVariant(3));
    ui->AmountComboBox->addItem("4", QVariant(4));
    ui->AmountComboBox->addItem("5", QVariant(5));
    ui->AmountComboBox->addItem("6", QVariant(6));
}

CorsairExternalHub::~CorsairExternalHub()
{
    delete ui;
}

void CorsairExternalHub::changeEvent(QEvent *event)
{
    if(event->type() == QEvent::LanguageChange)
    {
        ui->retranslateUi(this);
    }
}

void CorsairExternalHub::loadFromSettings(const json& data)
{
    if(data.contains("device_command"))
    {
        int device_command = data["device_command"].get<int>();
        int index = -1;

        for(int i = 0; i < ui->DeviceComboBox->count(); i++)
        {
            QPair<int,int> pair = ui->DeviceComboBox->itemData(i).value<QPair<int,int>>();
            if(pair.first == device_command)
            {
                index = i;
                break;
            }
        }

        if (index != -1) {
            ui->DeviceComboBox->setCurrentIndex(index);
        }

    }

    if(data.contains("device_amount"))
    {
        int deviceAmountId = data["device_amount"].get<int>();
        int index = ui->AmountComboBox->findData(deviceAmountId);
        if(index != -1)
        {
            ui->AmountComboBox->setCurrentIndex(index);
        }
    }
}

json CorsairExternalHub::saveSettings()
{
    json result;

    QPair<int,int> data             = ui->DeviceComboBox->currentData().value<QPair<int,int>>();
    result["device_command"]        = data.first;
    result["device_led_channels"]   = data.second;
    result["device_display_name"]   = ui->DeviceComboBox->currentText().toStdString();
    result["device_amount"]         = ui->AmountComboBox->currentData().toInt();

    return result;
}

bool CorsairExternalHub::isDataValid()
{
    return true;
}

static BaseManualDeviceEntry* SpawnCorsairExternalHub(const json& data)
{
    CorsairExternalHub* entry = new CorsairExternalHub;
    entry->loadFromSettings(data);
    return entry;
}

REGISTER_MANUAL_DEVICE_TYPE("Corsair External Hub", "CorsairExternalHub", SpawnCorsairExternalHub);
