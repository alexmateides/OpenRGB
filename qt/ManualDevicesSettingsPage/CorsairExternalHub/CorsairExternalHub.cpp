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
#include <LogManager.h>
#include "ResourceManager.h"
#include "RGBController.h"

#include "CorsairExternalHub.h"
#include "ui_CorsairExternalHub.h"
#include "nlohmann/json.hpp"

using json = nlohmann::json;

CorsairExternalHub::CorsairExternalHub(QWidget *parent) :
    BaseManualDeviceEntry(parent),
    ui(new Ui::CorsairExternalHub)
{
    qRegisterMetaType<device_definition>("device_definition");

    ui->setupUi(this);

    /*---------------------------------------------------------------------*\
    | Connect event listener                                                |
    \*---------------------------------------------------------------------*/
    connect(
        ui->DeviceComboBox,
        QOverload<int>::of(&QComboBox::currentIndexChanged),
        this,
        &CorsairExternalHub::onDeviceComboBoxChanged
    );

    /*---------------------------------------------------------------------*\
    | Device name, <index, device command, led channels, max amount, fan>   |
    \*---------------------------------------------------------------------*/
    for(int i = 0; i < HUB_DEVICE_COUNT; i++)
    {
        const hub_device &dev   = hub_devices[i];
        ui->DeviceComboBox->addItem(dev.device_name, QVariant::fromValue(dev.values));
    }

    /*---------------------------------------------------------------------*\
    | Hub can host up to 9 defined devices                                  |
    \*---------------------------------------------------------------------*/
    char buffer[4];
    for(int i = 1; i <= HUB_MAX_AMOUNT; i++)
    {
        snprintf(buffer, sizeof(buffer), "%d", i);
        ui->AmountComboBox->addItem(buffer, QVariant(i));
    }

    /*---------------------------------------------------------------------*\
    | Bind hub to specific controller                                       |
    \*---------------------------------------------------------------------*/
    std::vector<RGBController*> controllers = ResourceManager::get()->GetRGBControllers();
    for(unsigned int controller_idx = 0; controller_idx < controllers.size(); controller_idx++)
    {
        RGBController* controller = controllers[controller_idx];
        if(controller->GetName() == "Corsair Commander Core XT")
        {
            ui->ControllerComboBox->addItem(controller->GetName().c_str(), QVariant(controller->GetSerial().c_str()));
        }
    }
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

void CorsairExternalHub::onDeviceComboBoxChanged(int index)
{
    if(index < 0 || index >= ui->DeviceComboBox->count())
    {
        LOG_WARNING("[CorsairExternalHub] Invalid index %d for maximum size of %d", index, ui->DeviceComboBox->count());
        return;
    }

    device_definition dev = ui->DeviceComboBox->itemData(index).value<device_definition>();

    /*---------------------------------------------------------*\
    | Clear element                                             |
    \*---------------------------------------------------------*/
    ui->AmountComboBox->clear();

    /*---------------------------------------------------------*\
    | Add maximum amount                                        |
    \*---------------------------------------------------------*/
    char buffer[4];
    for(int i = 1; i <= dev.device_max_amount; i++)
    {
        snprintf(buffer, sizeof(buffer), "%d", i);
        ui->AmountComboBox->addItem(buffer, QVariant(i));
    }
}

void CorsairExternalHub::loadFromSettings(const json& data)
{
    if(data.contains("device_index"))
    {
        int device_index = data["device_index"].get<int>();
        int index = -1;

        for(int i = 0; i < ui->DeviceComboBox->count(); i++)
        {
            device_definition pair = ui->DeviceComboBox->itemData(i).value<device_definition>();
            if(pair.device_index == device_index)
            {
                index = i;
                break;
            }
        }

        if(index != -1)
        {
            ui->DeviceComboBox->setCurrentIndex(index);
        }
    }

    if(data.contains("device_amount"))
    {
        int device_amount_id = data["device_amount"].get<int>();
        int index = ui->AmountComboBox->findData(device_amount_id);
        if(index != -1)
        {
            ui->AmountComboBox->setCurrentIndex(index);
        }
    }

    if(data.contains("device_controller"))
    {
        std::string device_controller = data["device_controller"].get<std::string>();
        int index = ui->ControllerComboBox->findData(QString::fromStdString(device_controller));
        if(index != -1)
        {
            ui->ControllerComboBox->setCurrentIndex(index);
        }
    }
}

json CorsairExternalHub::saveSettings()
{
    json result;

    device_definition data          = ui->DeviceComboBox->currentData().value<device_definition>();
    result["device_index"]          = data.device_index;
    result["device_command"]        = data.device_command;
    result["device_led_channels"]   = data.device_led_channels;
    result["device_is_fan"]         = data.device_is_fan;
    result["device_display_name"]   = ui->DeviceComboBox->currentText().toStdString();
    result["device_amount"]         = ui->AmountComboBox->currentData().toInt();
    result["device_controller"]     = ui->ControllerComboBox->currentData().toString().toStdString();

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
